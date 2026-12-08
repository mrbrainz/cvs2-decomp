// Tests for tools/readme_progress.mjs (TD-111). Run: node --test tools/test_readme_progress.mjs
import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { execFileSync } from 'node:child_process';
import { fileURLToPath } from 'node:url';

const tool = path.join(path.dirname(fileURLToPath(import.meta.url)), 'readme_progress.mjs');
const match = (matched, asm) => JSON.stringify({ inventory: {
  functions: 13909, matched: matched + 456, include_asm: asm + 2189, revision: 'abc1234',
  game: { functions: 11264, matched, include_asm: asm },
  library: { functions: 2638, matched: 453, include_asm: 2185 } } });

function fixture() {
  const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'readme-progress-'));
  fs.writeFileSync(path.join(dir, 'README.md'), '# title\nsummary line\n\n## Setup\nsteps\n');
  fs.writeFileSync(path.join(dir, 'm.json'), match(10934, 330));
  return dir;
}
const run = (dir, ...args) => execFileSync('node', [tool, ...args], { cwd: dir, encoding: 'utf8',
  env: { ...process.env, README_PROGRESS_ROOT: dir }, stdio: ['ignore', 'pipe', 'pipe'] });

test('generate inserts one block after the summary, is idempotent, and --check passes', () => {
  const dir = fixture();
  run(dir, '--match-json', 'm.json');
  const once = fs.readFileSync(path.join(dir, 'README.md'), 'utf8');
  assert.match(once, /^# title\nsummary line\n\n<!-- progress:start/);
  assert.match(once, /\| \*\*Game code\*\* \| 10,934 \| 11,264 \| 330 \| \*\*97\.07%\*\* \|/);
  assert.match(once, /game%20code%20matched-97\.07%25-brightgreen/);
  assert.match(once, /game%20code%20matched-97\.07%25-brightgreen\) !\[library code matched\]\(https:\/\/img\.shields\.io\/badge\/library%20code%20matched-17\.17%25-blue\)/);
  assert.doesNotMatch(once, /milestone/i);
  assert.match(once, /## Setup\nsteps\n$/);
  run(dir, '--match-json', 'm.json');
  assert.equal(fs.readFileSync(path.join(dir, 'README.md'), 'utf8'), once);
  assert.equal(once.split('progress:start').length, 2);
  run(dir, '--check', '--match-json', 'm.json');
});

test('ee-gcc matches in tools/libmatch count only while still INCLUDE_ASM in src/', () => {
  const dir = fixture();
  fs.mkdirSync(path.join(dir, 'src')); fs.mkdirSync(path.join(dir, 'tools/libmatch'), { recursive: true });
  fs.writeFileSync(path.join(dir, 'src/adx.c'), 'INCLUDE_ASM("asm/nonmatchings/adx", ADXA_One);\nINCLUDE_ASM("asm/nonmatchings/adx", ADXA_Two);\n');
  fs.writeFileSync(path.join(dir, 'tools/libmatch/matched.txt'), '# header\nadx ADXA_One\nadx ADXA_Two\nsdk sceBuiltFromC\n');
  run(dir, '--match-json', 'm.json');
  const out = fs.readFileSync(path.join(dir, 'README.md'), 'utf8');
  assert.match(out, /\| Library \/ SDK \| 455 \| 2,638 \| 2,185 \| 17\.25% \|/);
  assert.match(out, /\| ↳ matched with ee-gcc 2\.9, kept asm \(tools\/libmatch\) \| 2 \| \| \| 0\.08% \|/);
  assert.match(out, /library%20code%20matched-17\.25%25-blue/);
  assert.equal(JSON.parse(fs.readFileSync(path.join(dir, 'docs/progress/stats.json'), 'utf8')).library_gcc.matched, 2);
});

test('--check fails when the match numbers change; missing build keeps stored numbers', () => {
  const dir = fixture();
  run(dir, '--match-json', 'm.json');
  fs.writeFileSync(path.join(dir, 'm2.json'), match(10940, 324));
  assert.throws(() => run(dir, '--check', '--match-json', 'm2.json'));
  run(dir, '--match-json', 'missing.json'); // no numbers available -> stats.json kept
  assert.match(fs.readFileSync(path.join(dir, 'README.md'), 'utf8'), /10,934/);
});

test('hook stages the block on a path-limited commit of a src file, in both indexes', () => {
  const dir = fixture();
  const git = (...a) => execFileSync('git', a, { cwd: dir, encoding: 'utf8', stdio: ['ignore', 'pipe', 'pipe'] });
  git('init', '-q'); git('config', 'user.email', 't@t'); git('config', 'user.name', 't');
  run(dir, '--match-json', 'm.json');
  const readme = path.join(dir, 'README.md'); // stale block for the hook to repair
  fs.writeFileSync(readme, fs.readFileSync(readme, 'utf8').replace('| 10,934 |', '| 1 |'));
  fs.mkdirSync(path.join(dir, 'src')); fs.writeFileSync(path.join(dir, 'src/a.c'), 'int a;\n');
  git('add', '.'); git('commit', '-q', '-m', 'base');
  fs.mkdirSync(path.join(dir, '.githooks'));
  // Hook without a build: --match-json absent, so stats.json supplies the numbers.
  fs.writeFileSync(path.join(dir, '.githooks/pre-commit'), `#!/bin/sh\nREADME_PROGRESS_ROOT="${dir}" node "${tool}" --hook\n`, { mode: 0o755 });
  fs.writeFileSync(path.join(dir, '.githooks/post-commit'), `#!/bin/sh\nREADME_PROGRESS_ROOT="${dir}" node "${tool}" --post-commit\n`, { mode: 0o755 });
  git('config', 'core.hooksPath', '.githooks');
  git('add', '.githooks'); git('commit', '-q', '-m', 'hook');
  fs.writeFileSync(path.join(dir, 'src/a.c'), 'int b;\n');
  git('commit', '-q', '-m', 'src', '--', 'src/a.c');
  assert.match(git('show', 'HEAD:README.md'), /\| 10,934 \|/);
  assert.equal(git('status', '--porcelain'), '', git('diff') + '\n--cached--\n' + git('diff', '--cached'));
});

test('hook ignores commits that touch no progress input', () => {
  const dir = fixture();
  const git = (...a) => execFileSync('git', a, { cwd: dir, encoding: 'utf8', stdio: ['ignore', 'pipe', 'pipe'] });
  git('init', '-q'); git('config', 'user.email', 't@t'); git('config', 'user.name', 't');
  git('add', '.'); git('commit', '-q', '-m', 'base');
  fs.writeFileSync(path.join(dir, 'notes.txt'), 'x');
  git('add', 'notes.txt');
  run(dir, '--hook');
  assert.equal(fs.readFileSync(path.join(dir, 'README.md'), 'utf8'), '# title\nsummary line\n\n## Setup\nsteps\n');
});
