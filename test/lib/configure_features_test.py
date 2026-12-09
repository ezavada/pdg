#!/usr/bin/env python3
"""Feature selection and unavailable-target diagnostics; no network or builds."""
import os
import pty
from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
HELPER = ROOT / 'tools/configure-features.sh'

class ConfigureFeaturesTest(unittest.TestCase):
    def resolve(self, feature, mode, platform='linux'):
        with tempfile.TemporaryDirectory() as directory:
            script = f'''
source "{HELPER}"
PDG_ROOT="$PWD"; PLATFORM={platform}; BUILD_SUBDIR={platform}/x86_64
USE_GLFW=yes; USE_SYSTEM_NODE=no; PDG_CMAKE_OPTIONS=''
find_node_python() {{ return 1; }}
xcodebuild() {{ return 0; }}
xcrun() {{ return 0; }}
pkg-config() {{ return 1; }}
args=()
for feature in $PDG_FEATURES; do args+=("--$feature=off"); done
pdg_parse_features "${{args[@]}}" --{feature}={mode} --skip-install
# Isolate audio dependency checks from graphics dependency checks.
if [ "{feature}" = sound ] && [ "{mode}" != off ]; then
    PDG_GRAPHICS_MODE=auto
    PLATFORM=linux
    pdg_dependency_original=$(declare -f pdg_dependency)
    pdg_dependency() {{
        if [ "$1" = graphics ]; then return 0; fi
        eval "${{pdg_dependency_original/pdg_dependency/pdg_dependency_impl}}"
        pdg_dependency_impl "$@"
    }}
fi
pdg_resolve_features
pdg_report
'''
            return subprocess.run(['bash', '-c', script], cwd=directory, capture_output=True, text=True)

    def test_auto_disables_missing_dependency(self):
        result = self.resolve('sound', 'auto')
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn('sound: no — required dependency missing', result.stdout)
        self.assertNotIn('installation declined', result.stdout)
        self.assertNotIn('installation failed', result.stdout)
        self.assertNotIn('graphics: yes', result.stdout)
        self.assertIn('libopenal-dev', result.stdout)
        self.assertIn('https://ffmpeg.org/download.html', result.stdout)

    def test_jsc_auto_uses_sdk_instead_of_bundled_engine(self):
        result = self.resolve('jsc', 'auto', platform='darwin')
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn('jsc: no — iOS uses the SDK JavaScriptCore framework', result.stdout)
        self.assertIn('--jsc=on', result.stdout)

    def test_explicit_jsc_on_retains_bundled_engine(self):
        result = self.resolve('jsc', 'on', platform='darwin')
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertNotIn('jsc: no', result.stdout)

    def test_on_rejects_missing_dependency(self):
        result = self.resolve('sound', 'on')
        self.assertEqual(result.returncode, 1)
        self.assertIn('--sound=on', result.stdout)

    def test_off_skips_dependency_probe(self):
        result = self.resolve('sound', 'off')
        self.assertEqual(result.returncode, 0)
        self.assertIn('sound: no — deliberately disabled', result.stdout)
        self.assertNotIn('libopenal-dev', result.stdout)

    def test_disabled_make_target_does_not_run_prerequisites(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory)
            (path / 'Makefile').write_text('pdg-node: expensive\n\t@touch built\nexpensive:\n\t@touch dependency-built\n')
            env = dict(os.environ, PDG_NODE_ENABLED='no', PDG_NODE_REASON='missing Python', PDG_NODE_URL='https://www.python.org/downloads/')
            subprocess.run(['python3', str(ROOT / 'tools/configure-makefile.py')], cwd=directory, env=env, check=True)
            result = subprocess.run(['make', 'pdg-node'], cwd=directory, capture_output=True, text=True)
            self.assertNotEqual(result.returncode, 0)
            self.assertIn('missing Python', result.stdout)
            self.assertIn('./configure --node=on', result.stdout)
            self.assertFalse((path / 'dependency-built').exists())
            self.assertFalse((path / 'built').exists())

    def test_installation_requires_affirmative_permission(self):
        for answer, recipe, expected, reason in [
            ('n', 'touch installed', False, 'installation declined'),
            ('y', 'false', False, 'installation failed'),
            ('y', 'true', False, 'installation failed'),
            ('y', 'touch installed', True, None),
        ]:
            with self.subTest(answer=answer, recipe=recipe), tempfile.TemporaryDirectory() as directory:
                master, slave = pty.openpty()
                script = f'''source "{HELPER}"
PDG_BCPP_MODE=on; PDG_BCPP_ENABLED=yes
pdg_dependency bcpp 'test -f installed' 'https://example.org/dependency' '{recipe}'
status=$?
pdg_report
exit $status
'''
                child = subprocess.Popen(['bash', '-c', script], cwd=directory, stdin=slave, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
                os.close(slave)
                os.write(master, (answer + '\n').encode())
                output, errors = child.communicate(timeout=10)
                os.close(master)
                self.assertEqual((Path(directory) / 'installed').exists(), expected, output + errors)
                self.assertEqual(child.returncode, 0 if expected else 1)
                if reason:
                    self.assertIn(reason, output)
                else:
                    self.assertNotIn("bcpp: yes", output)
                    self.assertNotIn("installation failed", output)

    def test_invalid_mode_rejected(self):
        result = subprocess.run(['bash', '-c', f'source "{HELPER}"; pdg_parse_features --node=maybe'], capture_output=True, text=True)
        self.assertEqual(result.returncode, 1)

if __name__ == '__main__':
    unittest.main()
