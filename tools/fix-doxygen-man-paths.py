#!/usr/bin/env python3
"""Give Doxygen directory manuals stable names instead of build-machine paths."""
import hashlib
import pathlib
import re
import sys

root = pathlib.Path(sys.argv[1])
paths = list(root.rglob('*.3'))
renames = {}
for path in paths:
    first_line = path.read_text(encoding='utf-8').splitlines()[0]
    match = re.match(r'^\.TH "(.+) Directory Reference" ', first_line)
    if not match:
        continue
    title = match[1]
    if title.startswith(('/', '\\')) or re.match(r'^[A-Za-z]:', title):
        sys.exit('Directory title is absolute; enable FULL_PATH_NAMES and STRIP_FROM_PATH: ' + title)
    label = re.sub(r'[^A-Za-z0-9_-]', '_', title).strip('_') or 'source'
    suffix = hashlib.sha256(title.encode()).hexdigest()[:8]
    target = path.with_name('dir_' + label + '_' + suffix + '.3')
    if target != path:
        renames[path] = target
if len(set(renames.values())) != len(renames):
    sys.exit('Directory manual filenames collide')
for source, target in renames.items():
    if target.exists():
        sys.exit('Refusing to replace an existing manual: ' + str(target))
# Rewrite references before renaming so aliases and directory links stay valid.
for path in paths:
    original = path.read_text(encoding='utf-8')
    updated = original
    for source, target in renames.items():
        updated = updated.replace(source.name, target.name)
    if updated != original:
        path.write_text(updated, encoding='utf-8')
for source, target in renames.items():
    source.rename(target)
print('Normalized ' + str(len(renames)) + ' directory manual filenames.')
