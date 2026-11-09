#!/usr/bin/env python3
"""Stop PCSX2 at a game-state-synced frame (P04), the same rule as the recomp probe's CVS2_PROBE_PNG_AFTER.

  python3 tools/pcsx2_frames.py --sys 1,1,0 --k 46              run to the 46th flFlip after Sys[1..3] == 1,1,0
  python3 tools/pcsx2_frames.py --sys 1,1,0 --k 150 --from 46   already stopped at k=46: run 104 more flips

Sync: conditional breakpoints on flFlip (0x001359D4, once per frame) evaluated by PCSX2: k = 0 is the first flFlip
where Sys[1..3] (Sys = *(u32 *)0x3F2570) matches, then flFrame (0x3F1F5C) counts the k flips. The emulator is left paused at
flFlip entry of flip k; take the screenshot there (PCSX2 F8). The recomp saves the frame presented by flip k, so
the PCSX2 picture can be one flip behind: compare with neighbouring k when a frame looks shifted in time.
Needs the patched PCSX2 DebugServer (tools/pcsx2dbg.py) on 127.0.0.1:21512.
"""
import argparse
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

FLFLIP = 0x001359D4
SYS_PTR = 0x003F2570


def read(d, addr, n):
    return bytes.fromhex(d.call('read_memory', address=addr, length=n)['hex'])


def sys_bytes(d):
    p = int.from_bytes(read(d, SYS_PTR, 4), 'little')
    return tuple(read(d, p, 4)) if 0 < p < 0x2000000 else None


FLFRAME = 0x003F1F5C   # flFrame, incremented once per flFlip


def run_to(d, want, k, start=None, timeout=600.0):
    """Run to flFlip entry k flips after the sync point; the conditions run inside PCSX2 (no per-frame round trip).

    Sync: Sys word & 0xFFFFFF00 == Sys[1..3] (Sys[0] ignored). Then flFrame == frame_at_sync + k.
    start: already paused at that k (the current flFrame then counts from it). Returns the k reached."""
    def run_until(cond):
        d.call('set_breakpoint', address=FLFLIP, condition=cond)
        try:
            d.call('resume')
            if d.wait_paused(timeout=timeout) is None:
                raise TimeoutError(f'condition not met in {timeout:.0f} s: {cond}')
        finally:
            d.call('remove_breakpoint', address=FLFLIP)

    def frame():
        return int.from_bytes(read(d, FLFRAME, 4), 'little')

    if start is None:
        word = want[0] << 8 | want[1] << 16 | want[2] << 24
        run_until(f'([[0x{SYS_PTR:x}]] & 0xFFFFFF00) == 0x{word:x}')
        start = 0
    target = frame() + (k - start)
    if k > start:
        run_until(f'[0x{FLFRAME:x}] == 0x{target:x}')
    return k, frame()


def main(argv=None):
    import pcsx2dbg
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--sys', required=True, help='Sys[1..3] to sync on, e.g. 1,1,0')
    ap.add_argument('--k', type=int, required=True, help='flips after the sync point')
    ap.add_argument('--from', dest='start', type=int, help='already stopped at this k (skip the sync)')
    args = ap.parse_args(argv)
    want = tuple(int(x, 0) for x in args.sys.split(','))
    d = pcsx2dbg.DebugServer()
    if not d.status().get('paused'):
        d.call('pause')
        d.wait_paused()
    k, fl = run_to(d, want, args.k, args.start)
    print(f'paused at flFlip, k={k} flFrame={fl}, Sys={sys_bytes(d)}')


if __name__ == '__main__':
    main()
