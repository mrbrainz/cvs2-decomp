#!/usr/bin/env python3
"""Regenerate the PS2Recomp output the port probe links against (P32). One command, no prior output needed.

  python3 tools/recomp_regen.py [--elf build/SLUS_202.46.elf] [--dir port/build/recomp-gen] [--force]

Steps (port/recomp/README.md "Run"): ps2_analyzer -> cfg.toml; ps2_recomp (pass 1, function starts only);
recomp_cfg.py (skip >= 0x36B080, stubs from overrides.txt + mmio) -> cfg2.toml; ps2_recomp (pass 2) -> DIR/out2.
Accepts the ninja-built ELF or the disc ELF (disc/SLUS_202.46; P98 hides its relocations). Needs the local ELF
and the built tools/compilers/ps2recomp/out. Output is disc-derived: stays in the ignored port/build tree, never in git. Exits non-zero unless pass 2 reports zero [error] lines. Prints the GENERATED path.
"""
import argparse
import pathlib
import shutil
import struct
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]

# P07: PS2Recomp stubs functions by exact name (ps2_runtime_calls::isStubName) to host handlers, whatever the config
# says. For these float libm internals the host math is not the PS2's (host rem_pio2f gave tan(0x3F7ADA3A) =
# 0x3FBECC5A, PCSX2 0x3FBECC5B; port/recomp/fpu_cases.txt), so the analyzer reads an ELF copy whose .strtab spells
# them differently (same length) and they are recompiled as guest code. PS2Recomp itself is not edited.
GUEST_RENAMES = {b'__ieee754_rem_pio2f': b'EEieee754_rem_pio2f', b'__kernel_sinf': b'EEkernel_sinf',
                 b'__kernel_cosf': b'EEkernel_cosf'}


# P98: the retail disc ELF keeps its linker relocations (.relmain, SHT_REL). ps2_recomp turns every relocated call to
# an SDK/libc name (memset, sprintf, sceGsSyncV, sceDmaSend ...) into a direct ps2_stubs:: call, which bypasses the
# runtime dispatch and so our HLE overrides (guest_bootstrap.cpp, init_thunks.cpp). The ninja-built ELF has no
# relocations, so its generated calls dispatch through the runtime. Retyping REL/RELA sections to an unused LOUSER
# type hides them from the analyzer and recompiler; the loaded bytes do not change.
SHT_REL, SHT_RELA, SHT_HIDDEN = 9, 4, 0x80000000 | 9


def hide_relocations(data):
    """Retype every SHT_REL/SHT_RELA section header of a 32-bit LE ELF in place; returns the count."""
    if data[:4] != b'\x7fELF' or data[4] != 1 or data[5] != 1:
        sys.exit('renamed_elf: not a 32-bit little-endian ELF')
    shoff, = struct.unpack_from('<I', data, 0x20)
    shentsize, shnum = struct.unpack_from('<HH', data, 0x2E)
    hidden = 0
    for i in range(shnum):
        at = shoff + i * shentsize + 4
        if struct.unpack_from('<I', data, at)[0] in (SHT_REL, SHT_RELA):
            struct.pack_into('<I', data, at, SHT_HIDDEN)
            hidden += 1
    return hidden


def renamed_elf(src, dst):
    """Copy src to dst with GUEST_RENAMES applied to whole NUL-terminated names in the ELF string tables
    and relocation sections hidden (hide_relocations)."""
    data = bytearray(src.read_bytes())
    hide_relocations(data)
    for old, new in GUEST_RENAMES.items():
        assert len(old) == len(new)
        hits = 0
        start = 0
        while (i := data.find(b'\0' + old + b'\0', start)) >= 0:
            data[i + 1:i + 1 + len(old)] = new
            hits += 1
            start = i + 1
        if hits == 0:
            sys.exit('renamed_elf: %s not found in %s' % (old.decode(), src))
    dst.write_bytes(bytes(data))


def run(cmd, log):
    with open(log, 'w') as f:
        r = subprocess.run([str(c) for c in cmd], cwd=ROOT, stdin=subprocess.DEVNULL, stdout=f, stderr=subprocess.STDOUT)
    if r.returncode:
        sys.exit('%s failed (%d), see %s' % (pathlib.Path(cmd[0]).name, r.returncode, log))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--elf', default='build/SLUS_202.46.elf')
    ap.add_argument('--dir', default='port/build/recomp-gen')
    ap.add_argument('--force', action='store_true', help='regenerate even if out2 exists')
    a = ap.parse_args()
    d = ROOT / a.dir
    tools = ROOT / 'tools/compilers/ps2recomp/out'
    analyzer, recomp = tools / 'ps2xAnalyzer/ps2_analyzer', tools / 'ps2xRecomp/ps2_recomp'
    if not (ROOT / a.elf).exists():
        sys.exit('missing %s: cannot regenerate (local-only input)' % a.elf)
    for t in (analyzer, recomp):
        if not t.exists():
            sys.exit('missing %s: build PS2Recomp first (port/recomp/README.md Build)' % t)
    out2 = d / 'out2'
    if out2.exists() and any(out2.glob('*.cpp')) and not a.force:
        print(out2)
        return
    if d.exists():
        shutil.rmtree(d)
    d.mkdir(parents=True)
    rel = lambda p: p.relative_to(ROOT)  # the analyzer writes repo-relative paths into the toml
    elf = d / 'guest.elf'
    renamed_elf(ROOT / a.elf, elf)
    run([analyzer, rel(elf), rel(d / 'cfg.toml')], d / 'analyzer.log')
    run([recomp, rel(d / 'cfg.toml')], d / 'pass1.log')
    run([sys.executable, 'tools/recomp_cfg.py', rel(d / 'cfg.toml'), rel(d / 'cfg2.toml'),
         '--funcs', rel(d / 'output'), '--output', rel(out2)], d / 'cfg.log')
    run([recomp, rel(d / 'cfg2.toml')], d / 'pass2.log')
    errors = sum('[error]' in line for line in open(d / 'pass2.log', errors='replace'))
    n = len(list(out2.glob('*.cpp')))
    if errors:
        sys.exit('pass 2 reported %d [error] lines (see %s)' % (errors, d / 'pass2.log'))
    print('%d functions, 0 errors' % n, file=sys.stderr)
    print(out2)


if __name__ == '__main__':
    main()
