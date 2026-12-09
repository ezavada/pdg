#!/usr/bin/env python3
"""Audit a generated HTML reference, including linked companion pages and assets."""
import pathlib, sys
from html.parser import HTMLParser
from urllib.parse import unquote, urlsplit

class Page(HTMLParser):
    def __init__(self, path):
        super().__init__()
        self.links, self.ids = [], set()
        self.feed(path.read_text(encoding='utf-8'))

    def handle_starttag(self, tag, attributes):
        attributes = dict(attributes)
        if 'id' in attributes:
            self.ids.add(attributes['id'])
        if tag == 'a' and 'name' in attributes:
            self.ids.add(attributes['name'])
        for key in ('href', 'src'):
            if attributes.get(key):
                self.links.append(attributes[key])

root = pathlib.Path(sys.argv[1]).resolve()
kind = 'TypeDoc' if 'typescript' in root.parts else 'Doxygen'
if not (root / 'index.html').is_file():
    sys.exit('Missing ' + kind + ' entry page: ' + str(root))
pages = {path: Page(path) for path in root.rglob('*.html')}
failures, checked = set(), 0
for path, page in list(pages.items()):
    for link in page.links:
        url = urlsplit(link)
        if url.scheme or url.netloc:
            continue
        target = (path.parent / unquote(url.path)).resolve() if url.path else path
        if not target.exists():
            failures.add(str(path.relative_to(root)) + ': missing ' + link)
            continue
        checked += 1
        if url.fragment and target.suffix == '.html':
            if target not in pages:
                pages[target] = Page(target)
            if unquote(url.fragment) not in pages[target].ids:
                failures.add(str(path.relative_to(root)) + ': missing anchor ' + link)
if failures:
    print('\n'.join(sorted(failures)[:30]), file=sys.stderr)
    sys.exit(str(len(failures)) + ' broken ' + kind + ' links')
print('Validated ' + str(checked) + ' local ' + kind + ' links and companion anchors.')
