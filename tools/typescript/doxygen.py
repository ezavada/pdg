#!/usr/bin/env python3
"""Convert Doxygen XML prose to Markdown without parsing XML with regexes."""
import json, pathlib, re, sys, xml.etree.ElementTree as ET
xml = pathlib.Path(sys.argv[1])
roots = [ET.parse(file).getroot() for file in sorted(xml.glob('*.xml')) if file.name != 'index.xml']
refs = {}
for root in roots:
 for compound in root.findall('compounddef'):
  owner = compound.findtext('compoundname', '').replace('pdg::', '').replace('::', '.')
  refs[compound.get('id')] = owner
  for member in compound.findall('.//memberdef'):
   refs[member.get('id')] = (owner + '.' if owner != 'pdg' else '') + member.findtext('name', '')
# Doxygen can inline simple records into group/parent pages. Its tag file
# records actual HTML locations; XML compound IDs alone are not page URLs.
links = {}
members_by_anchor = {}
tagfile = xml.parent / 'references.xml'
if tagfile.exists():
 tags = ET.parse(tagfile).getroot()
 compounds_by_name = {}
 members_by_anchor = {}
 for compound in tags.findall('compound'):
  name = compound.findtext('name', '').replace('pdg::', '').replace('::', '.')
  filename = compound.findtext('filename', '')
  anchor = compound.findtext('anchor', '')
  if filename: compounds_by_name[name] = filename + ('#' + anchor if anchor else '')
  for docanchor in compound.findall('.//docanchor'):
   if docanchor.text and docanchor.get('file'):
    members_by_anchor[docanchor.text] = docanchor.get('file') + '#' + docanchor.text
  for member in compound.findall('member'):
   anchorfile = member.findtext('anchorfile', '')
   anchor = member.findtext('anchor', '')
   if anchorfile and anchor: members_by_anchor[anchor] = anchorfile + '#' + anchor
 for refid, name in refs.items():
  match = re.match(r'^(.*)_1([^_].*)$', refid)
  target = members_by_anchor.get(match.group(2)) if match else compounds_by_name.get(name)
  if target: links[refid] = target
def render(node):
 if node is None: return ''
 tag = node.tag
 if tag == 'sp': return ' '
 if tag == 'linebreak': return '\n'
 if tag == 'programlisting':
  return '\n```js\n'+'\n'.join(render(line) for line in node.findall('codeline'))+'\n```\n'
 content = (node.text or '') + ''.join(render(child)+(child.tail or '') for child in node)
 if tag in ['bold','emphasis','computeroutput']:
  mark = {'bold':'**','emphasis':'*','computeroutput':'`'}[tag]; return mark+content+mark
 if tag == 'ref':
  target = refs.get(node.get('refid'), '')
  # Preserve links to the companion JavaScript reference. TypeDoc's local
  # reflection links are added separately for names exported by its entry point.
  refid = node.get('refid','')
  match = re.match(r'^(.*)_1([^_].*)$', refid)
  compound, anchor = (match.group(1),match.group(2)) if match else (refid,'')
  target = links.get(refid) or members_by_anchor.get(anchor) or compound+'.html'+('#'+anchor if anchor else '')
  return '['+content+'](../../../javascript/html/'+target+')'
 if tag == 'ulink': return '['+content+']('+node.get('url','')+')'
 if tag == 'parameterlist':
  lines=[]
  for item in node.findall('parameteritem'):
   description = render(item.find('parameterdescription')).strip()
   for name in item.findall('parameternamelist/parametername'): lines.append('@param '+render(name)+' - '+description)
  return '\n'+'\n'.join(lines)+'\n'
 if tag == 'simplesect':
  kind = node.get('kind','')
  if kind == 'return': return '\n@returns '+content.strip()+'\n'
  return '\n\n**'+kind.capitalize()+':** '+content.strip()+'\n\n'
 if tag in ['title','heading']: return '\n\n### '+content.strip()+'\n\n'
 if tag == 'listitem': return '\n- '+content.strip()+'\n'
 if tag == 'row': return '\n| '+' | '.join(render(entry).strip() for entry in node.findall('entry'))+' |\n'
 if tag == 'para': return content+'\n\n'
 return content
members=[];seen=set();compounds=[]
for root in roots:
 for compound in root.findall('compounddef'):
  owner = compound.findtext('compoundname','').replace('pdg::','').replace('::','.')
  compounds.append({'name':owner,'prose':render(compound.find('detaileddescription')).strip()})
  for member in compound.findall('.//memberdef'):
   if member.get('id') in seen: continue
   seen.add(member.get('id'))
   if member.get('kind') != 'function': continue
   # Group XML can repeat class methods: qualifiedname identifies their owner.
   qualified = member.findtext('qualifiedname','').replace('pdg::','').replace('::','.')
   name = qualified or ((owner+'.' if owner!='pdg' else '')+member.findtext('name',''))
   params=[{'name':p.findtext('declname',''),'type':''.join(p.find('type').itertext()) if p.find('type') is not None else ''} for p in member.findall('param')]
   prose='\n\n'.join(value for value in [render(member.find('briefdescription')).strip(),render(member.find('detaileddescription')).strip()] if value)
   members.append({'name':name,'params':params,'prose':prose,'id':member.get('id')})
json.dump({'members':members,'compounds':compounds},sys.stdout)
