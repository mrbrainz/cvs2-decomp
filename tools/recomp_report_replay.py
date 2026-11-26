#!/usr/bin/env python3
"""P102: replay a player crash/freeze report in the probe and check it reaches the same failure.

A report folder (written by cvs2 to <save dir>/reports/<time>-<kind>/, or by the probe with CVS2_PROBE_REPORT)
holds report.txt, pad.txt (the session's pad script since boot) and mc0/mc1 (the cards at start). This copies the
folder (the replay writes to the cards), runs the probe with that pad script and cards (plus the report's
CVS2_FORCE_FAIL test aid, if any) and compares the failure lines of both reports.

  python3 tools/recomp_report_replay.py REPORT_DIR [--out DIR] [--probe PATH] [--elf PATH] [--disc PATH]

Exit 0: same failure (kind, address, flip, EE threads pc/ra, Sys/PLW hashes). vsync_tick is not compared: under
the player's host-clock pacing (P94) it counts wall-clock vsyncs, not game state.
"""
import argparse
import os
import pathlib
import shutil
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
COMPARED = ('kind', 'address', 'flip', 'running_thread', 'thread', 'sys_ptr', 'sys_hash', 'plw0_hash', 'plw1_hash')


def failure_lines(text):
    """The report lines that must repeat in a replay, in order."""
    return [line for line in text.splitlines() if line.split('=', 1)[0] in COMPARED]


def field(text, name):
    for line in text.splitlines():
        if line.startswith(name + '='):
            return line.split('=', 1)[1]
    return ''


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('report')
    ap.add_argument('--out', help='work directory (default: try/scratch/p102/replay-<report name>)')
    ap.add_argument('--probe', default=str(ROOT / 'port/build/recomp-O1/probe'))
    ap.add_argument('--elf', default=str(ROOT / 'build/SLUS_202.46.elf'))
    ap.add_argument('--disc', default=str(ROOT / 'disc'))
    ap.add_argument('--seconds', type=int, default=3600)
    a = ap.parse_args(argv)
    report = pathlib.Path(a.report).resolve()
    original = (report / 'report.txt').read_text()
    out = pathlib.Path(a.out or ROOT / 'try/scratch/p102' / ('replay-' + report.name)).resolve()
    shutil.rmtree(out, ignore_errors=True)
    shutil.copytree(report, out / 'R')
    (out / 'report').mkdir(parents=True)
    env = dict(os.environ, PORT_SAVE_DIR=str(out / 'R'), CVS2_PROBE_PAD='@' + str(out / 'R/pad.txt'),
               CVS2_PROBE_SECONDS=str(a.seconds), CVS2_PROBE_REPORT=str(out / 'report'))
    env.pop('CVS2_FORCE_FAIL', None)
    if field(original, 'force'):
        env['CVS2_FORCE_FAIL'] = field(original, 'force')
    with open(out / 'probe.log', 'w') as log:
        subprocess.run([a.probe, a.elf, a.disc], cwd=out, env=env, stdout=log, stderr=subprocess.STDOUT)
    new = sorted((out / 'report').glob('2*/report.txt'))
    if not new:
        print(f'REPLAY FAILED: the probe wrote no report (log {out / "probe.log"})')
        return 1
    want, got = failure_lines(original), failure_lines(new[0].read_text())
    if want == got:
        print(f'REPLAY SAME FAILURE: kind={field(original, "kind")} flip={field(original, "flip")} ({new[0].parent})')
        return 0
    print('REPLAY DIFFERS')
    for w, g in zip(want + [''] * len(got), got + [''] * len(want)):
        if w != g:
            print(f'  report: {w}\n  replay: {g}')
    return 1


if __name__ == '__main__':
    sys.exit(main())
