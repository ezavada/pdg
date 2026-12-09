#!/usr/bin/env python3
"""Require kit navigation to reach formatted guides, rather than directory pages."""
import pathlib
import sys
from html.parser import HTMLParser
from urllib.parse import urlsplit

root = pathlib.Path(sys.argv[1])
required = {
    'game_kits': {'kit_tilegrid', 'kit_hexgrid', 'kit_planets', 'kit_mapview',
                  'kit_lipsync', 'kit_mapview_assets', 'kit_map_reader'},
    'kit_hexgrid': {'kit_tilegrid'},
    'kit_mapview': {'kit_mapview_assets', 'kit_map_reader'},
    'kit_mapview_assets': {'kit_map_reader'},
}
guides = set(required) | set().union(*required.values())

class Guide(HTMLParser):
    def __init__(self, path):
        super().__init__()
        self.links, self.headings, self.examples = set(), 0, 0
        self.feed(path.read_text(encoding='utf-8'))

    def handle_starttag(self, tag, attrs):
        attrs = dict(attrs)
        if tag == 'a' and attrs.get('href'):
            url = urlsplit(attrs['href'])
            if not url.scheme and not url.netloc:
                self.links.add(url.path)
        if tag == 'h2':
            self.headings += 1
        if tag == 'div' and 'fragment' in attrs.get('class', '').split():
            self.examples += 1

failures = []
for name in sorted(guides):
    path = root / (name + '.html')
    if not path.is_file():
        failures.append('Missing guide: ' + path.name)
        continue
    guide = Guide(path)
    if not guide.headings or not guide.examples:
        failures.append(path.name + ': missing formatted sections or examples')
    for href in guide.links:
        if href.lower().endswith(('.md', '.markdown')):
            failures.append(path.name + ': unrendered Markdown link ' + href)
    if name in {'game_kits', 'kit_lipsync'}:
        for asset in ['ipa-viseme-chart.html', 'ipa-viseme-chart.pdf', 'ipa-viseme-map.csv']:
            href = '../../kits/lipsync/' + asset
            if href not in guide.links:
                failures.append(path.name + ': missing chart/reference link ' + href)
    for target in required.get(name, set()):
        if target + '.html' not in guide.links:
            failures.append(path.name + ': missing direct HTML guide link ' + target + '.html')
if failures:
    sys.exit('\n'.join(failures))
print('Validated ' + str(len(guides)) + ' formatted kit guides and their navigation.')
