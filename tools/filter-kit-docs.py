#!/usr/bin/env python3
"""Resolve kit guide and reference links for Doxygen's published HTML."""
import pathlib
import re
import sys
from urllib.parse import unquote, urlsplit

source = pathlib.Path(sys.argv[1]).resolve()
text = source.read_text(encoding='utf-8')
sys.stdout.reconfigure(encoding='utf-8')
asset_root = pathlib.Path(__file__).resolve().parent.parent / 'kits/lipsync'
reference_assets = {
    'ipa-viseme-chart.html', 'ipa-viseme-chart.pdf', 'ipa-viseme-map.csv',
    'ipa-viseme-map.json', 'IPA_chart_2020.svg', 'atlas-layout.json',
    'artwork-prompts.json', 'asset-provenance.json',
}

def guide_link(match):
    label, destination = match.groups()
    url = urlsplit(destination)
    if url.scheme or url.netloc:
        return match[0]
    target = (source.parent / unquote(url.path)).resolve()
    if not target.is_file():
        return match[0]
    if url.path.lower().endswith(('.md', '.markdown')):
        page = re.search(r'\\page\s+([A-Za-z_]\w*)\b', target.read_text(encoding='utf-8'))
        if not page:
            return match[0]
        href = page[1] + '.html'
    elif target.parent == asset_root and target.name in reference_assets:
        href = '../../kits/lipsync/' + target.name
    elif target.parent == asset_root / 'poses' and target.suffix.lower() == '.png':
        href = '../../kits/lipsync/poses/' + target.name
    else:
        return match[0]
    if url.query:
        href += '?' + url.query
    if url.fragment:
        href += '#' + url.fragment
    return '[' + label + '](' + href + ')'

# Preserve literal examples while rewriting ordinary Markdown links.
fence = None
for line in text.splitlines(keepends=True):
    marker = re.match(r'^\s*(`{3,}|~{3,})', line)
    if marker:
        if fence is None:
            fence = marker[1][0]
        elif marker[1][0] == fence:
            fence = None
        sys.stdout.write(line)
    elif fence:
        sys.stdout.write(line)
    else:
        sys.stdout.write(re.sub(r'(?<!!)\[([^\]]+)\]\(([^)\s]+)\)', guide_link, line))
