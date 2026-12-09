#!/usr/bin/env python3
"""Check generated man-page aliases, including chains, cycles and real targets."""
import pathlib
import re
import sys

root = pathlib.Path(sys.argv[1]).resolve()
pages = {path.resolve(): path.read_text(encoding='utf-8') for path in root.rglob('*.3')}
if not pages:
    sys.exit('No manual pages found in ' + str(root))
aliases, failures = {}, set()
for path, content in pages.items():
    match = re.fullmatch(r'\.so\s+(\S+)', content.strip())
    if match:
        target = (root / match[1]).resolve()
        aliases[path] = target
        if not target.is_relative_to(root):
            failures.add(path.name + ': alias escapes the manual directory: ' + match[1])
        elif target not in pages:
            failures.add(path.name + ': missing alias target ' + match[1])
    elif not content.startswith('.TH '):
        failures.add(path.name + ': expected a full manual page or .so alias')
for start in aliases:
    seen, current = set(), start
    while current in aliases:
        if current in seen:
            failures.add(start.name + ': alias cycle reaches ' + current.name)
            break
        seen.add(current)
        current = aliases[current]
if failures:
    sys.exit('\n'.join(sorted(failures)[:30]) + '\n' + str(len(failures)) + ' invalid manual links/pages')
print('Validated ' + str(len(aliases)) + ' man-page aliases and ' +
      str(len(pages) - len(aliases)) + ' full manuals; no missing targets or cycles.')
