"""Isolated setup tests: no persistent registration or model calls."""
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import tomllib
import unittest

import match_setup as setup


class SetupTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(prefix='matching setup ')
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        for name, text in {'tools/match_mcp.py': '', 'docs/matching-worker.md': '',
                           'AGENTS.md': 'docs/matching-worker.md CONTEXT.md',
                           'CLAUDE.md': '@CONTEXT.md\n'}.items():
            path = self.root / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(text)

    def invoke(self, *args):
        return subprocess.run([sys.executable, setup.__file__, '--root', str(self.root), *args],
                              capture_output=True, text=True)

    def test_preview_apply_parity_and_idempotence(self):
        self.assertEqual(self.invoke().returncode, 0)
        self.assertFalse((self.root / '.mcp.json').exists())
        self.assertEqual((self.root / 'CLAUDE.md').read_text(), '@CONTEXT.md\n')
        result = self.invoke('--apply')
        self.assertEqual(result.returncode, 0, result.stderr)
        claude = json.loads((self.root / '.mcp.json').read_text())['mcpServers'][setup.NAME]
        codex = tomllib.loads((self.root / '.codex/config.toml').read_text())['mcp_servers'][setup.NAME]
        self.assertEqual({k: claude[k] for k in ('command', 'args')}, codex)
        self.assertEqual((self.root / 'CLAUDE.md').read_text(), '@AGENTS.md\n')
        self.assertEqual(setup.plan(self.root, Path(sys.executable)), {})

    def test_preserves_unrelated_config(self):
        (self.root / '.mcp.json').write_text('{"other": 1, "mcpServers": {"else": {"command": "x"}}}')
        (self.root / '.codex').mkdir()
        original = '# user comment\nmodel = "unchanged"\n[mcp_servers.other]\ncommand = "x"\n'
        (self.root / '.codex/config.toml').write_text(original)
        self.assertEqual(self.invoke('--apply').returncode, 0)
        self.assertTrue((self.root / '.codex/config.toml').read_text().startswith(original.rstrip()))
        self.assertEqual(json.loads((self.root / '.mcp.json').read_text())['other'], 1)

    def test_conflicts_and_malformed_files_write_nothing(self):
        for name, text in [('.mcp.json', '{'), ('.mcp.json', '{"mcpServers":{"cvs2-matching":{}}}'),
                           ('.codex/config.toml', '['),
                           ('.codex/config.toml', '[mcp_servers."cvs2-matching"]\ncommand="foreign"'),
                           ('CLAUDE.md', 'custom instructions')]:
            with self.subTest(name=name, text=text):
                path = self.root / name
                path.parent.mkdir(parents=True, exist_ok=True)
                before = path.read_text() if path.exists() else None
                path.write_text(text)
                self.assertEqual(self.invoke('--apply').returncode, 2)
                self.assertEqual(path.read_text(), text)
                if before is None:
                    path.unlink()
                else:
                    path.write_text(before)

    def test_symlink_escape_and_bad_interpreter(self):
        (self.root / '.codex').symlink_to(self.root.parent)
        self.assertEqual(self.invoke('--apply').returncode, 2)
        self.assertFalse((self.root / '.mcp.json').exists())
        self.assertEqual(self.invoke('--python', 'relative').returncode, 2)


if __name__ == '__main__':
    unittest.main()
