#!/usr/bin/env python3
"""P208: replay a native crash or freeze report headless and check it reaches the same failure.

A player's report folder (<save>/reports/<time>-<kind>/, port/tools/wasm_host_player.c) holds report.txt, pad.txt and
maybe sticks.txt (the input since boot) and saves/ (the *.sav files and plugins.json as they were at start). This copies
the saves to a work folder, runs the native executable on them as a headless, unpaced player with that input
(PORT_PAD_REPLAY), with the report's settings that change the game (CARRIED), and compares kind and frame. Enabled
plugins are read from where the player had them (PORT_PLUGIN_DIR, else <save>/plugins) unless --plugins says otherwise.
A freeze is only looked for --stall seconds without a frame.

  python3 port/tools/report_replay.py REPORT_DIR [--bin PATH] [--disc ISO|DIR] [--out DIR] [--plugins DIR] [--runs N] [--cpu]

Exit 0: every run failed with the report's kind at its frame. 1: a run differed. 2: the report cannot be replayed.
"""
import argparse
import json
import os
import pathlib
import shutil
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
CARRIED = ('PORT_FORCE_FAIL', 'PORT_SAVE_FLOW', 'PORT_STAFF_CREDIT', 'PORT_BOOT_ONE_HP', 'PORT_BOOT_FULL_HP')


class Unusable(Exception):
    pass


def parse_report(text):
    """(fields, settings) of a report.txt: 'name: value' lines, then the indented PORT_* settings."""
    fields, settings, in_settings = {}, {}, False
    for line in text.splitlines():
        if line == 'settings:':
            in_settings = True
        elif in_settings:
            if line.startswith('  PORT_') and '=' in line:
                name, value = line[2:].split('=', 1)
                settings[name] = value
        elif ': ' in line:
            name, value = line.split(': ', 1)
            fields[name] = value
    return fields, settings


def plugin_dir(report, settings, override=None):
    """The folder the report's enabled plugins are in, or None when none is enabled."""
    listing = report / 'saves/plugins.json'
    try:
        enabled = json.loads(listing.read_text()).get('enabled') if listing.exists() else None
    except (ValueError, AttributeError):
        return None   # the game ignores an unreadable list too
    if not enabled:
        return None
    found = pathlib.Path(override or settings.get('PORT_PLUGIN_DIR') or report.parent.parent / 'plugins').resolve()
    if not found.is_dir():
        raise Unusable(f'the report had plugins on ({", ".join(map(str, enabled))}) but {found} is missing: pass --plugins')
    return found


def replay_env(report, fields, settings, save, stall, plugins=None, cpu=False):
    """The environment of the replay; only PORT_* variables named here reach the game."""
    if not (report / 'pad.txt').exists():
        raise Unusable('no pad.txt (a harness run, or PORT_BOOT_PAD drove the pads: its script is in report.txt)')
    if settings.get('PORT_SAVE_FLOW') == 'card':
        raise Unusable('PORT_SAVE_FLOW=card: reports do not keep the memory card folders')
    if not fields.get('frame', '').isdigit():
        raise Unusable(f'the failure came before the first frame (frame: {fields.get("frame")})')
    env = {k: v for k, v in os.environ.items() if not k.startswith('PORT_')}
    env.update({k: settings[k] for k in CARRIED if k in settings})
    env.update(PORT_SAVE_DIR=str(save), PORT_PAD_REPLAY=str(report / 'pad.txt'), PORT_HEADLESS='1', PORT_GPU='0' if cpu else '1',
               PORT_NO_DIALOG='1', PORT_NO_PACE='1', PORT_STALL_SECONDS=str(stall),
               PORT_BOOT_FRAMES=str(int(fields['frame']) + 600))   # a replay that does not fail ends here
    if plugins:
        env['PORT_PLUGIN_DIR'] = str(plugins)
    return env


def replay(report, binary, disc, out, stall, plugins, cpu):
    """Runs one replay; returns (the original's fields, the new report's fields or None, the new report's folder)."""
    fields, settings = parse_report((report / 'report.txt').read_text())
    save = out / 'save'
    env = replay_env(report, fields, settings, save, stall, plugin_dir(report, settings, plugins), cpu)
    disc = disc or settings.get('PORT_DISC_IMAGE') or settings.get('PORT_DISC_DIR')
    if not disc or not pathlib.Path(disc).exists():
        raise Unusable(f'no disc at {disc}: pass --disc')
    disc = pathlib.Path(disc).resolve()
    if disc.is_dir() and disc.name == 'PS2':
        disc = disc.parent   # --disc takes the folder holding PS2/
    shutil.rmtree(out, ignore_errors=True)
    out.mkdir(parents=True)
    if (report / 'saves').is_dir():
        shutil.copytree(report / 'saves', save)
    else:
        save.mkdir()
    with open(out / 'run.log', 'w') as log:
        subprocess.run([str(binary), '--play', '--disc', str(disc)], cwd=out, env=env, stdin=subprocess.DEVNULL,
                       stdout=log, stderr=subprocess.STDOUT)
    new = sorted(save.glob('reports/*/report.txt'))
    if not new:
        return fields, None, None
    return fields, parse_report(new[0].read_text())[0], new[0].parent


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('report')
    ap.add_argument('--bin', default=str(ROOT / 'try/scratch/p151/wasm2c/boot_slice'))
    ap.add_argument('--disc', help='disc image or folder (default: the one the report names)')
    ap.add_argument('--out', help='work folder, emptied first (default: try/scratch/p208/replay-<report name>)')
    ap.add_argument('--plugins', help='folder of the plugins the report had on')
    ap.add_argument('--stall', type=int, default=10, help='seconds without a frame that count as a freeze')
    ap.add_argument('--cpu', action='store_true', help='draw on the CPU raster (about 8 times slower)')
    ap.add_argument('--runs', type=int, default=1)
    a = ap.parse_args(argv)
    report = pathlib.Path(a.report).resolve()
    out = pathlib.Path(a.out).resolve() if a.out else ROOT / 'try/scratch/p208' / ('replay-' + report.name)
    binary = pathlib.Path(a.bin).resolve()
    if out == report or out in report.parents:
        ap.error(f'--out {out} holds the report')
    for n in range(1, a.runs + 1):
        work = out / f'run{n}'
        try:
            if not binary.is_file():
                raise Unusable(f'no executable at {binary} (make -C port bootslice-native)')
            want, got, folder = replay(report, binary, a.disc, work, a.stall, a.plugins, a.cpu)
        except (Unusable, OSError) as e:
            print(f'report_replay: {e}')
            return 2
        if got is None:
            print(f'REPLAY DID NOT FAIL: run {n} wrote no report; expected {want["kind"]} at frame {want["frame"]} ({work / "run.log"})')
            return 1
        if want.get('build') != got.get('build') and n == 1:
            print(f'note: the report is from build {want.get("build")}, the replay from {got.get("build")}')
        if (want['kind'], want['frame']) != (got['kind'], got['frame']):
            print(f'REPLAY DIFFERS: run {n} gave {got["kind"]} at frame {got["frame"]} ({got["message"]}); '
                  f'expected {want["kind"]} at frame {want["frame"]} ({want["message"]}) ({folder})')
            return 1
        print(f'REPLAY SAME FAILURE: run {n} {got["kind"]} at frame {got["frame"]} ({folder})')
    return 0


if __name__ == '__main__':
    sys.exit(main())
