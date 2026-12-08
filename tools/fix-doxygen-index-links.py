#!/usr/bin/env python3
"""Repair Doxygen 1.18 member-index alphabet links using its emitted content.

Doxygen can link the first letter to the overview instead of its split page,
spell punctuation anchors differently from their IDs, and omit alphabet anchors
from short single-page lists. Keep valid links unchanged. Never invent targets:
resolve split pages from existing IDs and add missing IDs to actual list entries.
"""
import pathlib
import re
import sys
from html import unescape
from html.parser import HTMLParser
from urllib.parse import unquote, urlsplit


class IndexPage(HTMLParser):
    def __init__(self, text):
        super().__init__()
        self.ids = set()
        self.feed(text)

    def handle_starttag(self, tag, attrs):
        attrs = dict(attrs)
        if 'id' in attrs:
            self.ids.add(attrs['id'])


def family(name):
    match = re.match(r'^(functions(?:_(?:func|vars|type|enum|eval|prop|evnt|rela))?)(?:_|\.)', name)
    return match[1] if match else None


def repair(root):
    paths = sorted(root.glob('functions*.html'))
    texts = {p: p.read_text(encoding='utf-8') for p in paths}
    original = dict(texts)
    added = 0
    for path, text in list(texts.items()):
        ids = IndexPage(text).ids
        # Only short lists have no group headings; their quick alphabet links
        # can point directly at the first member beginning with that letter.
        if not any(anchor.startswith('index_') for anchor in ids):
            def anchor_entry(match):
                nonlocal added
                label = unescape(re.sub(r'<[^>]+>', '', match[1])).strip()
                if not label:
                    return match[0]
                anchor = 'index_' + label[0].lower()
                if anchor in ids or 'href="#' + anchor + '"' not in text:
                    return match[0]
                ids.add(anchor)
                added += 1
                return '<li id="' + anchor + '">' + match[1] + '</li>'
            texts[path] = re.sub(r'<li>(.*?)</li>', anchor_entry, text, flags=re.S)
    ids = {p: IndexPage(t).ids for p, t in texts.items()}
    destinations = {}
    for path, anchors in ids.items():
        for anchor in anchors:
            if anchor.startswith('index_'):
                destinations.setdefault((family(path.name), anchor), set()).add(path)
    fixed = 0
    for path, text in texts.items():
        def fix_link(match):
            nonlocal fixed
            url = urlsplit(unescape(match[1]))
            if url.scheme or url.netloc or not url.fragment.startswith('index_'):
                return match[0]
            target = (path.parent / unquote(url.path)) if url.path else path
            group = family(target.name)
            if not group or (target in ids and url.fragment in ids[target]):
                return match[0]
            anchor = url.fragment
            letter = anchor[len('index_'):]
            if len(letter) == 1 and not letter.isalnum():
                anchor = 'index__' + format(ord(letter), '02X')
            choices = destinations.get((group, anchor), set())
            if len(choices) != 1:
                return match[0]  # The subsequent link audit must report this.
            destination = next(iter(choices))
            fixed += 1
            return 'href="' + destination.name + '#' + anchor + '"'
        result = re.sub(r'href="([^"]*)"', fix_link, text)
        if result != original[path]:
            path.write_text(result, encoding='utf-8')
    print(f'Doxygen member index: repaired {fixed} links and {added} missing letter anchors in {root}')


if __name__ == '__main__':
    for directory in sys.argv[1:]:
        repair(pathlib.Path(directory).resolve())
