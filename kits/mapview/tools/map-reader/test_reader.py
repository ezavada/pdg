import copy
import importlib.util
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
import cv2
import numpy as np
from shapely.geometry import LineString, Point, Polygon
from geometry import fit_block, parallel_edges

HERE = Path(__file__).resolve().parent
spec = importlib.util.spec_from_file_location('read_map', HERE / 'read-map.py')
reader = importlib.util.module_from_spec(spec); spec.loader.exec_module(reader)


class ReaderTests(unittest.TestCase):
    def test_rectangle_and_parallel_roads_have_geometric_dimensions(self):
        shape = np.array([[10,10],[50,10],[50,30],[10,30]],np.int32)
        block = fit_block(shape,inset=0)
        self.assertEqual(block['kind'],'rectangle')
        self.assertAlmostEqual(Polygon(block['points']).area,800,places=3)
        edges = parallel_edges([[0,0],[100,0],[140,40]],10)
        for i, a in enumerate([[0,0],[100,0]]):
            direction = np.array([[100,0],[40,40]][i],float)
            for edge in edges:
                segment = np.array(edge[i+1])-edge[i]
                self.assertLess(abs(np.cross(segment,direction))/np.linalg.norm(direction),.02)
        self.assertAlmostEqual(LineString(edges[0]).distance(Point(50,0)),5,places=3)
        with self.assertRaises(ValueError): parallel_edges([[0,0],[0,0]],5)

    def test_new_scan_initialization_conversion_and_saved_corrections(self):
        with tempfile.TemporaryDirectory() as folder:
            folder=Path(folder);image=np.full((256,320,3),235,np.uint8)
            cv2.rectangle(image,(35,35),(90,75),(100,100,100),-1)
            cv2.rectangle(image,(120,40),(155,80),(100,100,100),-1)
            cv2.rectangle(image,(210,35),(295,80),(70,70,70),-1) # excluded pseudo-legend
            cv2.line(image,(35,150),(280,150),(55,55,55),1);cv2.line(image,(35,158),(280,158),(55,55,55),1)
            source=folder/'scan.png';cv2.imwrite(str(source),image);profile_file=folder/'test.json'
            subprocess.run([sys.executable,str(HERE/'read-map.py'),'init',str(source),'--profile',str(profile_file),
                '--title','Test town','--date','1844'],check=True,capture_output=True)
            profile=json.loads(profile_file.read_text(encoding='utf-8'))
            profile['exclude']=[{'id':'legend','reason':'test','points':[[200,20],[310,20],[310,100],[200,100]]}]
            profile['labels']=[{'id':'street-name','text':'Old High Street','position':[130,140],'size':6,'angle':0,'kind':'road','priority':1,'minZoom':10}]
            profile_file.write_text(json.dumps(profile))
            profile,_,loaded,checksum=reader.read_profile(profile_file)
            drawing=reader.build_drawing(profile,loaded,checksum)
            self.assertEqual(drawing['date'],1844)
            self.assertGreaterEqual(len(drawing['blocks']),2)
            self.assertTrue(all(not Polygon(b['points']).intersects(Polygon(profile['exclude'][0]['points'])) for b in drawing['blocks']))
            self.assertEqual(drawing['labels'][0]['text'],'Old High Street')
            self.assertTrue(any(r['origin']=='detected' for r in drawing['roads']), 'Parallel road edges are read from a different image')
            b=drawing['blocks'][0];profile['overrides'][b['id']]={'center':[55,110],'size':[20,12],'angle':0,'kind':'rectangle'}
            profile['remove']=[drawing['blocks'][1]['id']]
            modified=reader.build_drawing(profile,loaded,checksum)
            moved=next(item for item in modified['blocks'] if item['id']==b['id'])
            self.assertEqual(moved['center'],[55,110]);self.assertEqual(moved['size'],[20,12])
            self.assertNotIn(drawing['blocks'][1]['id'],[b['id']for b in modified['blocks']])
            profile_file.write_text(json.dumps({**profile,'source':{**profile['source'],'sha256':'bad'}}))
            with self.assertRaisesRegex(ValueError,'SHA-256'):reader.read_profile(profile_file)

    def test_london_has_no_legend_or_blocks_in_water_and_reproduces(self):
        base=HERE.parent.parent
        profile,_,image,checksum=reader.read_profile(base/'profiles/london-1862.json')
        actual=json.loads((base/'assets/london-1862-drawing.json').read_text(encoding='utf-8'))
        self.assertEqual(reader.build_drawing(profile,image,checksum),actual)
        excluded=[Polygon(f['points']) for f in actual['exclude']]
        reserved=[Polygon(f['points']) for f in actual['areas']]
        for block in actual['blocks']:
            polygon=Polygon(block['points'])
            self.assertTrue(polygon.is_valid)
            self.assertTrue(all(polygon.intersection(p).area<.001 for p in excluded+reserved))
        for label in actual['labels']:
            self.assertTrue(all(not p.contains(Point(label['position'])) for p in excluded))
        thames=next(a for a in actual['areas']if a['id']=='thames')
        self.assertTrue(Polygon(thames['points']).contains(Point(1918,1350)), 'London Bridge crosses the Thames')
        self.assertLess(actual['statistics']['polygons']/actual['statistics']['blocks'],.05)


if __name__=='__main__':unittest.main()
