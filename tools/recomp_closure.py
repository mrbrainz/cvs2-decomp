#!/usr/bin/env python3
"""Inventory direct init edges in local PS2Recomp output; never copies guest code.

Stops at fl* boundaries and includes main's pre-loop callees only. Indirect
edges are intentionally not guessed: execution must stop on a missing target.
"""
import argparse
import json
import pathlib
import re

ROOTS = [0x134D00, 0x126A10, 0x144F00, 0x13C410, 0x13C050, 0x2D7C80]
# flInitialize's IOP/GS callees from its JALs 0x1350EC..0x1356F4 (the init thunk
# calls them synchronously). fl* names here are guest bodies, not host shims.
FLINIT_CALLEES = [0x106648, 0x10AC30, 0x10CD88, 0x10D260, 0x10BE30, 0x10BDF8,
                  0x107E68, 0x124020, 0x2D9680, 0x2EA090, 0x2EA190, 0x100348,
                  0x1021A0, 0x102178, 0x1038F0, 0x123750, 0x1001A8, 0x101DF8,
                  0x134460,
                  # 0x135700..0x135784: memcard/sound/ADX/pad init, VRAM clear,
                  # sceGsSyncV, sceGsSyncVCallback, flPS2InitRenderState.
                  0x2D96D0, 0x2EA120, 0x2EA1C0, 0x2D8CC0, 0x135C00, 0x100B80,
                  0x101A68, 0x1269A0]
# flPS2GetSystemMemoryHandle 0x1243B0 (JAL 0x123788) allocates via guest mflRegister.
# Indirect (JALR) targets observed by the s74r probe, source -> target. Evidence only
# for this init path; not a complete indirect closure.
INDIRECT = {
    0x2F0750: 0x2FFBDC,  # adxm_unlock_002F0750
    0x2F06D0: 0x2FFBB4,  # adxm_lock_002F06D0
    0x2F9710: 0x2F6700,  # dvCiEntryErrFunc
    0x2F9568: 0x2F6740,  # dvCiGetInterface
    0x2FAAD0: 0x2F6700,  # htCiEntryErrFunc
    0x2FA770: 0x2F6740,  # htCiGetInterface via addDevice
}
# Reached from flInitialize's tail (s74r): leaf/guest-RAM flib bodies.
GUEST_FLIB = {0x124020, 0x123750, 0x134460, 0x1243B0, 0x135C00, 0x1269A0,
              0x124290, 0x124420, 0x124430, 0x127320, 0x127790, 0x135ED0,
              0x135EE0, 0x2D8BE0, 0x2D8D30,
              # s76r: flPS2GetSystemTmpBuff, bump over state+0x3E0/0x3E4 (guest RAM).
              0x124570,
              # s76r: flPS2DmaAddQueue, guest DMA queue under DI/EI (flPS2SendRenderState_ALPHA 0x127B9C).
              0x1237F0,
              # s76r: flSetRenderState (JAL main 0x145108) and its leaf math / GS packet callees.
              0x126A10, 0x1248F0, 0x1255F0, 0x125A60, 0x1275E0, 0x127BC0, 0x127C70,
              0x127300,  # flPS2SetClearColor: one store to 0x45F150
              # s76r: flmatrMakeProjection (JAL flSetRenderState) and leaf matrix/trig
              # callees over the guest matrix tables at 0x4553F0..0x455D30.
              0x1246E0, 0x124760, 0x124840, 0x124660, 0x125C30, 0x125CB0, 0x125830,
              0x1249E0, 0x124D50,  # flmatMakeViewport / flmatMakeClipViewport (flmatrMakeViewport)
              0x12A2B0}  # flCompactClay: `return 1` (JAL AR_free_model_all 0x143F50)


def inventory(directory):
    files = {}
    for f in pathlib.Path(directory).glob('*_0x*.cpp'):
        name, address = f.stem.rsplit('_0x', 1)
        files[int(address, 16)] = (name, f)
    seen, boundary, pending = set(), {}, ROOTS + FLINIT_CALLEES + list(INDIRECT)
    while pending:
        address = pending.pop()
        if address in seen:
            continue
        seen.add(address)
        if address not in files:
            continue
        name, path = files[address]
        if name.startswith('fl') and address not in GUEST_FLIB:
            boundary[address] = name
            continue
        pending.extend(int(a, 16) for a in re.findall(
            r'dispatchGuestBranch\(rdram, ctx, 0x([0-9a-fA-F]+)u', path.read_text()))
        pending.extend(int(a, 16) for a in re.findall(
            r'\b\w+_0x([0-9a-fA-F]+)\(rdram, ctx, runtime\)', path.read_text()))
    return files, seen, boundary


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('generated')
    ap.add_argument('--json', action='store_true')
    args = ap.parse_args()
    _, seen, boundary = inventory(args.generated)
    if args.json:
        print(json.dumps({f'0x{a:08X}': n for a, n in sorted(boundary.items())}, indent=2))
    else:
        print(f'direct init closure: {len(seen)} addresses; {len(boundary)} flib boundaries')
        for a, name in sorted(boundary.items()):
            print(f'{name} 0x{a:08X}')


if __name__ == '__main__':
    main()
