#!/usr/bin/env python3
"""Finish generated make recipes using configure's resolved feature state."""
import os
import re
from pathlib import Path

TARGETS = {
    'node': ['node', 'node-modules', 'pdg-node', 'pdg', 'pdg-libs', 'pdg-tests', 'pdg-cmake-refresh'],
    'graphics': ['pdg-tests'],
    'chipmunk': ['chipmunk', 'chipmunk-js'],
    'glfw': ['glfw'],
    'ios': ['pdg-ios'],
    'jsc': ['jsc'],
    'xcode': ['xcode'],
    'bcpp': ['bcpp'],
    'bindings-gen': ['js-interfaces'],
    'docs-gen': ['docs', 'pdg-docs'],
    'pure-js': ['pdg-js', 'pdg-js-rebuild', 'pdg-js-release', 'pdg-js-release-rebuild', 'pdg-js-unit-tests', 'pdg-js-ui-tests'],
}

def main():
    path = Path('Makefile')
    text = path.read_text()
    disabled = {}
    for feature, targets in TARGETS.items():
        key = 'PDG_' + feature.upper().replace('-', '_')
        if os.environ.get(key + '_ENABLED') == 'no':
            reason = os.environ.get(key + '_REASON', 'unavailable')
            details = [f'{feature}: {reason}', f'Enable: ./configure --{feature}=on']
            for name in ('URL', 'INSTALL'):
                value = os.environ.get(key + '_' + name)
                if value:
                    details.append(value)
            for target in targets:
                disabled.setdefault(target, []).extend(details)
    # Remove complete old rules (including prerequisites) before adding diagnostics.
    for target, messages in disabled.items():
        text = re.sub(r'^' + re.escape(target) + r':[^\n]*\n(?:\t[^\n]*\n)*', '', text, flags=re.M)
        text += f'\n.PHONY: {target}\n{target}:\n'
        for message in messages:
            # Single-quoted shell literal; protect make's variable expansion too.
            quoted = "'" + message.replace('$', '$$').replace("'", "'\"'\"'") + "'"
            text += f'\t@printf "%s\\n" {quoted}\n'
        text += '\t@false\n'
    if os.environ.get('PDG_NODE_ENABLED') == 'no':
        text = text.replace('superclean: node-clean clean', 'superclean: clean')
    if 'bcpp' not in disabled:
        text += '\n.PHONY: bcpp\nbcpp:\n\t@bash "$(PDG_ROOT)/tools/build-bcpp.sh" "$(PDG_ROOT)" "$(PDG_BUILD_SUBDIR)"\n'
    # Keep the default build limited to available targets and print test commands
    # only after all of its prerequisites have succeeded (including under make -j).
    def available(match):
        targets = [t for t in match.group(1).split() if t not in disabled]
        rule = 'all: ' + ' '.join(targets)
        if not targets:
            return rule + '\n\t@echo "No default build targets enabled; run make help."'
        messages = ['', 'Build Succeeded', '']
        if 'pdg' in targets:
            if os.environ.get('PDG_GRAPHICS_ENABLED') == 'no':
                messages += ['Headless build configured; GUI test runners are unavailable.',
                             'Run unit tests with: ./test/unit']
            else:
                messages.append('Test runners: ./test/unit, ./test/ui, ./test/perf, ./test/demo')
        if 'pdg-node' in targets:
            messages.append('Node unit tests: ./test/unit --node')
        if any(t in targets for t in ('pdg-js', 'pdg-js-rebuild')):
            messages += ['Web unit tests: ./test/unit --web',
                         'Web UI tests: ./test/ui --web']
        return rule + ''.join(f'\n\t@echo "{message}"' for message in messages) + '\n\t@echo ""'
    text = re.sub(r'^all:([^\n]*)', available, text, flags=re.M)
    path.write_text(text)

if __name__ == '__main__':
    main()
