#!/usr/bin/env python3
"""P13: PSP o32 build pipeline for Capcom vs. SNK 2.

Prepares src/ snapshots (live_args.py + wasm_fix.py), compiles all game TUs,
shared shims, game helpers, and newlib single-precision libm as MIPS o32 objects
via Homebrew LLVM clang, generates o32 signature adapters from LLVM IR, emits a
zero-initialised .bss.port_guest_image (0 disc bytes in the binary) + runtime
relocation tables from SLUS_202.46, and emits hole stubs for unlinked/asm
symbols.
"""
import argparse
import bisect
import concurrent.futures
import os
import pathlib
import re
import shutil
import struct
import subprocess
import sys

HERE = pathlib.Path(__file__).resolve().parent
PSP_DIR = HERE.parent
PORT_DIR = PSP_DIR.parent
ROOT_DIR = PORT_DIR.parent
PORT_TOOLS = PORT_DIR / 'tools'

sys.path.insert(0, str(PORT_TOOLS))
import data_init  # noqa: E402
import guest_image  # noqa: E402
import live_args  # noqa: E402

# Desktop-only / host-replaced shims excluded from the PSP headless build.
EXCLUDE_SHIMS = {
    'host_gpu_bgfx',
    'host_gpu_gl',
    'host_gpu_sdl3',
    'host_gpu_front',
    'host_gpu_import',
    'host_pad_sdl',
    'host_wasm',
    'host_rules',
    'host_plugin',
    'host_gameplay',
    'host_disc_check',
    'host_staff',
    'host_hal',
    'host_hal_batch',
    'host_fit',
    'host_asset',
    'host_iso',
    'host_padscript',
    'host_mem',
    'host_clay',
}

GAME_HELPERS = [
    'live_arg.c',
    'guest_main.c',
    'ar_holes.c',
    'net_holes.c',
    'draw2d_holes.c',
    'cs_holes.c',
]

NEWLIB_LIBM_SRCS = [
    'math/ef_pow.c', 'math/ef_rem_pio2.c', 'math/ef_sqrt.c',
    'math/kf_cos.c', 'math/kf_rem_pio2.c', 'math/kf_sin.c', 'math/kf_tan.c',
    'math/sf_atan.c', 'math/sf_cos.c', 'math/sf_fabs.c', 'math/sf_floor.c',
    'math/sf_isinf.c', 'math/sf_isnan.c', 'math/sf_sin.c', 'math/sf_tan.c',
    'math/wf_pow.c', 'math/wf_sqrt.c',
    'common/sf_copysign.c', 'common/sf_finite.c', 'common/sf_scalbn.c',
    'common/s_lib_ver.c', 'common/s_matherr.c',
]

MIPS_O32_FLAGS = [
    '--target=mipsel-unknown-elf',
    '-mips2', '-mfp32', '-msingle-float', '-mhard-float',
    '-G0', '-mno-gpopt', '-mno-abicalls', '-fno-pic',
    '-mno-check-zero-division',
    '-DPSP', '-D__PSP__',
]

VARIADIC_DECL = re.compile(r'\b(\w+)\s*\([^()]*\.\.\.\s*\)')
LL_DEFINE_HEAD = re.compile(r'^define\b([^@]*)@([A-Za-z_]\w*)\(')
LL_CALL = re.compile(r'\bcall\s+([^\n@]*?)@([A-Za-z_]\w*)\(')
LL_VARARG = re.compile(r'\(([^()]*)\.\.\.\)\s*$')
LL_PAREN_ATTR = re.compile(r'\b(?:range|captures|initializes|dereferenceable|dereferenceable_or_null|align)\([^()]*(?:\([^()]*\)[^()]*)*\)')

CTYPE = {'i32': 'int', 'i64': 'long long', 'f32': 'float', 'f64': 'double', 'void': 'void'}


def run(cmd, cwd=None):
    subprocess.run(list(map(str, cmd)), cwd=cwd, check=True, stdin=subprocess.DEVNULL)


def map_ll_type(t):
    t = LL_PAREN_ATTR.sub('', t).strip()
    if not t:
        return None
    for tok in t.split():
        if tok == 'void':
            return 'void'
        if tok == 'float':
            return 'f32'
        if tok == 'double':
            return 'f64'
        if tok == 'i64':
            return 'i64'
        if tok == 'ptr' or tok.endswith('*') or tok in ('i1', 'i8', 'i16', 'i32'):
            return 'i32'
    return None


def balanced_parens(line, start):
    """Return (inside_str, end_idx_after_rparen) for '(' at line[start - 1]."""
    i, depth = start, 1
    while i < len(line) and depth:
        if line[i] in '([{<':
            depth += 1
        elif line[i] in ')]}>':
            depth -= 1
        i += 1
    return line[start:i - 1], i


def split_top_level(s):
    parts, cur, depth = [], [], 0
    for ch in s:
        if ch in '([{<':
            depth += 1
        elif ch in ')]}>':
            depth -= 1
        if ch == ',' and depth == 0:
            parts.append(''.join(cur).strip())
            cur = []
        else:
            cur.append(ch)
    tail = ''.join(cur).strip()
    if tail:
        parts.append(tail)
    return parts


def parse_ll_sigs(ll_text):
    """Return (defs_dict, calls_dict) from LLVM IR text.
    defs_dict: {name: (params_tuple, ret)}
    calls_dict: {name: set_of_(params_tuple, ret)}
    """
    defs, calls = {}, {}
    for line in ll_text.splitlines():
        if line.startswith('define '):
            m = LL_DEFINE_HEAD.match(line)
            if m and '{' in line:
                ret = map_ll_type(m.group(1))
                raw_params, _ = balanced_parens(line, m.end())
                if ret and raw_params.strip() != '...' and ', ...' not in raw_params:
                    params, ok = [], True
                    for p in split_top_level(raw_params):
                        pt = map_ll_type(p)
                        if not pt:
                            ok = False
                            break
                        params.append(pt)
                    if ok:
                        defs[m.group(2)] = (tuple(params), ret)
            continue

        for m in LL_CALL.finditer(line):
            pre, name = m.group(1), m.group(2)
            if name.startswith('llvm.') or LL_VARARG.search(pre):
                continue
            ret = map_ll_type(pre)
            if not ret:
                continue
            arg_str, _ = balanced_parens(line, m.end())
            params, ok = [], True
            for a in split_top_level(arg_str):
                at = map_ll_type(a)
                if not at:
                    ok = False
                    break
                params.append(at)
            if ok:
                calls.setdefault(name, set()).add((tuple(params), ret))
    return defs, calls


def sig_code(sig):
    return ''.join(sig[0]) + '_' + sig[1]


def narrow_variadic(txt: str) -> str:
    """Variadic prototypes with 64-bit fixed parameters (a matching artefact; the definitions take 32-bit ones)
    as 32-bit: o32 passes s64 in a register pair, which shifts every later argument, and step 4 skips variadics."""
    return re.sub(r'^[\w *]+\([^;{}()]*, \.\.\.\);', lambda m: re.sub(r'\b([su])64\b(?! *\*)', r'\g<1>32', m.group(0)),
                  txt, flags=re.M)


def make_adapter(name, new, have, want):
    params = ', '.join('%s a%d' % (CTYPE[t], i) for i, t in enumerate(want[0])) or 'void'
    ints = ['a%d' % i for i, t in enumerate(want[0]) if t[0] == 'i']
    floats = ['a%d' % i for i, t in enumerate(want[0]) if t[0] == 'f']
    args = []
    for t in have[0]:
        pool = ints if t[0] == 'i' else floats
        args.append(pool.pop(0) if pool else '0')
    decl = '%s %s(%s);' % (CTYPE[have[1]], name, ', '.join(CTYPE[t] for t in have[0]) or 'void')
    call = '%s(%s)' % (name, ', '.join(args))
    if want[1] == 'void':
        body = call + ';'
    elif have[1] == 'void':
        body = call + '; return 0;'
    else:
        body = 'return %s;' % call
    return decl, '%s %s(%s) { %s }' % (CTYPE[want[1]], new, params, body)


def nm_syms(nm_bin, paths, flags):
    if not paths:
        return set()
    out = set()
    # Chunk to avoid command-line length limits
    for i in range(0, len(paths), 200):
        r = subprocess.run([str(nm_bin), *flags, *map(str, paths[i:i + 200])],
                           capture_output=True, text=True, check=True)
        for line in r.stdout.splitlines():
            s = line.strip()
            if not s or s.endswith(':'):
                continue
            out.add(s.split()[-1])
    return out


def emit_bss_guest_image_s(path, symbols, aliases, size, lo=guest_image.LO):
    """Emit zero-initialised .bss.port_guest_image assembly (0 disc bytes in binary)."""
    lines = [
        '\t.section\t.bss.port_guest_image,"aw",@nobits',
        '\t.globl\tport_guest_image',
        '\t.p2align\t6',
        'port_guest_image:',
        '\t.space\t%d' % size,
        '\t.size\tport_guest_image, %d' % size,
    ]
    for name in sorted(aliases):
        address, _, length = symbols[name]
        length = min(length or 4, lo + size - address)
        lines += [
            '\t.globl\t%s' % name,
            '\t.set\t%s, port_guest_image+%d' % (name, address - lo),
            '\t.size\t%s, %d' % (name, length),
        ]
    pathlib.Path(path).write_text('\n'.join(lines) + '\n')


BSS_START = 0x3F1F00
NON_PTR_SYMS = {'load_adrs_tbl', 'Keycode_table_101', 'Keypad_table', 'srcfile', 'two_over_pi', 'dm08_set_tbl'}
# Pointer words the matching build emits without a relocation (untyped data). wasm keeps the block at its PS2 address,
# so only this port sees them: bat_20_data[].d (loop_data*), set02_alp_mot (set02_e149_alp, set02_e148_alp), crule.p4.
EXTRA_PTRS = (0x38898C, 0x3889A0, 0x3889B4, 0x3889C8, 0x3F1420, 0x3F1424, 0x3F1B94)
PL_WORDS_RE = re.compile(r'^pl[0-9a-f]{2}_words$')


def compute_data_relocs(blob, relocated, calls, moved, symbols, lo=guest_image.LO, hi=guest_image.HI):
    """Offsets (addr - lo) of genuine R_MIPS_32 data pointers in [lo, hi)."""
    funcs = {a for _, (a, f, _) in symbols.items() if f}
    data_exact = {a for _, (a, f, _) in symbols.items() if not f}
    data_list = sorted((a, s, n) for n, (a, f, s) in symbols.items() if not f and s and a >= lo)
    d_starts = [a for a, _, _ in data_list]

    def enclosing_sym(addr):
        i = bisect.bisect_right(d_starts, addr) - 1
        if i >= 0 and addr < data_list[i][0] + data_list[i][1]:
            return data_list[i]
        return None

    pt_cache = {}

    def is_ptr_table(sa, ss):
        key = (sa, ss)
        if key in pt_cache:
            return pt_cache[key]
        if sa % 4 or ss % 4 or ss == 0 or sa - lo + ss > len(blob):
            pt_cache[key] = False
            return False
        ws = struct.unpack_from('<%dI' % (ss // 4), blob, sa - lo)
        ok = any(ws) and all(w == 0 or (lo <= w < hi) or w in funcs for w in ws)
        pt_cache[key] = ok
        return ok

    out = []
    for addr in sorted({*relocated, *EXTRA_PTRS}):
        if not (lo <= addr and addr + 4 <= lo + len(blob)):
            continue
        if addr in guest_image.NOT_POINTERS or addr in calls or addr in moved:
            continue
        word, = struct.unpack_from('<I', blob, addr - lo)
        if not (lo <= word < hi):
            continue
        si = enclosing_sym(addr)
        if si and (si[2] in NON_PTR_SYMS or PL_WORDS_RE.match(si[2])):
            continue
        if word in data_exact:
            out.append(addr - lo)
        elif word < BSS_START and si is not None and is_ptr_table(si[0], si[1]):
            out.append(addr - lo)
    return out


def emit_psp_guest_fixups(path, calls, moved, data_relocs, unresolved, lo=guest_image.LO, hi=guest_image.HI):
    out = [
        '/* GENERATED by port/psp/tools/psp_build.py (0 disc bytes in binary). */',
        '#include <stdint.h>',
        '#include <stdio.h>',
        '#include "psp_disc.h"',
        '#include "psp_entry.h"',
        'extern unsigned char port_guest_image[];',
    ]
    out += ['extern void %s();' % n for n in sorted(set(calls.values()))]
    out += ['extern unsigned char %s[];' % n for n in sorted(set(moved.values()))]
    out.append('static const struct { uint32_t off; void (*to)(); } calls[] = {')
    out += ['    {0x%X, %s},' % (addr - lo, fn) for addr, fn in sorted(calls.items())]
    out.append('    {0, 0}};')
    out.append('static const struct { uint32_t off; unsigned char *to; } moved[] = {')
    out += ['    {0x%X, %s},' % (addr - lo, sym) for addr, sym in sorted(moved.items())]
    out.append('    {0, 0}};')
    out.append('static const uint32_t data_relocs[] = {')
    for i in range(0, len(data_relocs), 12):
        chunk = ', '.join('0x%X' % o for o in data_relocs[i:i + 12])
        out.append('    %s,' % chunk)
    out.append('    0xFFFFFFFFu};')
    out.append('const char *const port_data_unresolved[] = {%s0};' % ''.join('"%s", ' % u for u in unresolved))
    out.append('''
static int read_elf_range(const char *elf_path, int have_disc, uint32_t slus_lsn,
                          uint32_t slus_sz, uint32_t offset, void *buf, uint32_t size) {
    if (have_disc) {
        if (offset > slus_sz || size > slus_sz - offset) return -1;
        return psp_disc_read_at((uint64_t)slus_lsn * PORT_ISO_SECTOR + offset, buf, size) == 0
                   ? (int)size : -1;
    }
    struct psp_read_args ra = {elf_path, offset, buf, size};
    return psp_read_file_range(&ra);
}

int port_guest_image_init(const char *elf_path) {
    unsigned char ehdr[52];
    unsigned phoff, phentsz, phnum, i, loaded = 0;
    uint32_t base = (uint32_t)(uintptr_t)port_guest_image;
    const char *disc_img = port_disc_image();
    uint32_t slus_lsn = 0, slus_sz = 0;
    int have_disc = (disc_img && port_iso_find(disc_img, "SLUS_202.46", &slus_lsn, &slus_sz) == 0);
    if (read_elf_range(elf_path, have_disc, slus_lsn, slus_sz, 0, ehdr, sizeof ehdr) != (int)sizeof ehdr) {
        printf("[boot] cannot read ELF header from %%s\\n", have_disc ? disc_img : elf_path);
        return -1;
    }
    if (ehdr[0] != 0x7F || ehdr[1] != 'E' || ehdr[2] != 'L' || ehdr[3] != 'F') {
        printf("[boot] %%s is not an ELF\\n", have_disc ? disc_img : elf_path);
        return -1;
    }
    phoff = ehdr[28] | (ehdr[29] << 8) | (ehdr[30] << 16) | (ehdr[31] << 24);
    phentsz = ehdr[42] | (ehdr[43] << 8);
    phnum = ehdr[44] | (ehdr[45] << 8);
    for (i = 0; i < phnum; i++) {
        unsigned char ph[32];
        uint32_t ptype, poff, pvaddr, pfilesz, slo, shi;
        if (phentsz < 32) break;
        if (read_elf_range(elf_path, have_disc, slus_lsn, slus_sz,
                           phoff + i * phentsz, ph, 32) != 32) return -1;
        ptype = ph[0] | (ph[1] << 8) | (ph[2] << 16) | (ph[3] << 24);
        if (ptype != 1) continue;
        poff = ph[4] | (ph[5] << 8) | (ph[6] << 16) | (ph[7] << 24);
        pvaddr = ph[8] | (ph[9] << 8) | (ph[10] << 16) | (ph[11] << 24);
        pfilesz = ph[16] | (ph[17] << 8) | (ph[18] << 16) | (ph[19] << 24);
        slo = pvaddr > 0x%Xu ? pvaddr : 0x%Xu;
        shi = (pvaddr + pfilesz) < 0x%Xu ? (pvaddr + pfilesz) : 0x%Xu;
        if (slo < shi) {
            uint32_t r_off = poff + (slo - pvaddr);
            void *r_buf = port_guest_image + (slo - 0x%Xu);
            uint32_t r_sz = shi - slo;
            if (read_elf_range(elf_path, have_disc, slus_lsn, slus_sz,
                               r_off, r_buf, r_sz) != (int)r_sz) {
                printf("[boot] short read at 0x%%X\\n", slo);
                return -1;
            }
            loaded += r_sz;
        }
    }
    for (i = 0; data_relocs[i] != 0xFFFFFFFFu; i++) {
        uint32_t *p = (uint32_t *)(port_guest_image + data_relocs[i]);
        *p = base + (*p - 0x%Xu);
    }
    for (i = 0; calls[i].to; i++)
        *(void (**)())(port_guest_image + calls[i].off) = calls[i].to;
    for (i = 0; moved[i].to; i++)
        *(unsigned char **)(port_guest_image + moved[i].off) = moved[i].to;
    printf("[boot] loaded %%u bytes EE data at 0x%%08x; relocated %u data, %u calls, %u moved\\n",
           loaded, (unsigned)base);
    return 0;
}
''' % (lo, lo, hi, hi, lo, lo, len(data_relocs), len(calls), len(moved)))
    pathlib.Path(path).write_text('\n'.join(out) + '\n')


def build_all(args):
    out = pathlib.Path(args.out).resolve()
    clang = pathlib.Path(args.clang)
    llvm_bin = clang.parent
    llvm_nm = llvm_bin / 'llvm-nm'
    pspdev = pathlib.Path(args.pspdev)
    psp_ar = pspdev / 'bin' / 'psp-ar'
    psp_nm = pspdev / 'bin' / 'psp-nm'
    psp_inc = ['-isystem', str(pspdev / 'psp' / 'include'), '-isystem', str(pspdev / 'psp' / 'sdk' / 'include')]

    (out / 'src').mkdir(parents=True, exist_ok=True)
    (out / 'game').mkdir(parents=True, exist_ok=True)
    (out / 'shims').mkdir(parents=True, exist_ok=True)
    (out / 'libm').mkdir(parents=True, exist_ok=True)

    # 1. Prepare src/ snapshot
    run([sys.executable, PORT_TOOLS / 'live_args.py', ROOT_DIR / 'src', '--all', out / 'src'])
    run([sys.executable, PORT_TOOLS / 'wasm_fix.py', out / 'src', ROOT_DIR / 'config' / 'symbol_addrs.txt'])

    # MIPS32 clang does not support __int128 (used only as a 16-byte copy type in cs_13B5A0.c)
    cs_copy = out / 'src' / 'cs_13B5A0.c'
    if cs_copy.exists():
        txt = cs_copy.read_text(errors='surrogateescape')
        txt = txt.replace('unsigned __int128', 'struct { unsigned long long lo, hi; }')
        cs_copy.write_text(txt, errors='surrogateescape')

    for p in (out / 'src').glob('*.c'):
        txt = p.read_text(errors='surrogateescape')
        new = narrow_variadic(txt)
        if new != txt:
            p.write_text(new, errors='surrogateescape')

    # Variadic names across src/
    variadic = set(live_args.HOST_VARIADIC) | {
        'printf', 'fprintf', 'sprintf', 'snprintf', 'vprintf', 'vfprintf', 'vsprintf', 'vsnprintf', 'sscanf'
    }
    for p in (out / 'src').glob('*.c'):
        variadic |= set(VARIADIC_DECL.findall(p.read_text(errors='replace')))

    tus = subprocess.run([sys.executable, PORT_TOOLS / 'game_tus.py'], capture_output=True, text=True, check=True).stdout.splitlines()

    section_flags = ['-ffunction-sections'] if getattr(args, 'function_sections', False) else []
    if getattr(args, 'hotprof', False):
        section_flags += ['-finstrument-functions-after-inlining', '-DCVS2_PSP_HOTPROF']
    game_flags = [
        '-std=gnu89', '-w', '-Wno-error=int-conversion', '-Wno-return-mismatch',
        '-Wno-error=incompatible-function-pointer-types', '-Wno-error=implicit-function-declaration',
        '-Wno-error=incompatible-pointer-types', '-fno-builtin', '-fcommon', '-fwrapv', '-O2',
        *section_flags,
        *MIPS_O32_FLAGS,
        '-I', str(PSP_DIR / 'include'), '-I', str(ROOT_DIR / 'include'), '-I', str(PORT_DIR / 'include'),
        '-include', str(PORT_DIR / 'include' / 'host_compat.h'),
        *psp_inc,
    ]
    shim_flags = [
        '-std=gnu11', '-D_DEFAULT_SOURCE', '-O2', '-fno-builtin',
        *section_flags,
        *MIPS_O32_FLAGS,
        '-I', str(PSP_DIR / 'include'), '-I', str(PORT_DIR / 'include'), '-I', str(PORT_DIR / 'shims'),
        '-I', str(PSP_DIR / 'host'),
        *psp_inc,
    ]

    def fast_flags(stem):
        # libc_o32 defines the functions psp_fast_mem.h maps to builtins; host_math's .ll goes through psp-fp-cc.pl
        if stem in ('libc_o32', 'host_math'):
            return shim_flags
        return [*shim_flags, '-include', str(PSP_DIR / 'include' / 'psp_fast_mem.h')]

    # Collect units: key -> (src_path, ll_path, obj_path, flags, renames, is_game_tu)
    units = {}
    for tu in tus:
        units[f'game/{tu}'] = [out / 'src' / f'{tu}.c', out / 'game' / f'{tu}.ll', out / 'game' / f'{tu}.o', game_flags, [], True]
    for h in GAME_HELPERS:
        stem = pathlib.Path(h).stem
        units[f'helper/{stem}'] = [PORT_DIR / 'game' / h, out / 'game' / f'{stem}.ll', out / 'game' / f'{stem}.o', game_flags, [], False]
    for s in sorted((PORT_DIR / 'shims').glob('*.c')):
        if s.stem in EXCLUDE_SHIMS:
            continue
        units[f'shim/{s.stem}'] = [s, out / 'shims' / f'{s.stem}.ll', out / 'shims' / f'{s.stem}.o', fast_flags(s.stem), [], False]
    psp_host_srcs = [
        'psp_main.c', 'libc_o32.c', 'psp_stubs.c', 'psp_clay.c', 'psp_ss.c',
        'psp_memprofile.c', 'psp_mem.c',
        'psp_fpu.c', 'psp_math_vfpu.c', 'psp_disc.c', 'psp_pad.c', 'psp_vblank.c',
        'psp_tex_ge.c', 'psp_gu_2d.c', 'psp_gu_mesh.c', 'psp_saveui.c',
        'psp_settings.c', 'psp_1p.c', 'psp_staff.c', 'psp_parity.c',
        'psp_gpu_bridge.c', 'psp_snd_bridge.c', 'psp_prof.c', 'psp_power.c',
        'psp_adx_stream.c', 'psp_vag_mix.c', 'psp_snd.c',
    ]
    if getattr(args, 'heapmap', False):
        psp_host_srcs.append('psp_heapmap.c')
    if getattr(args, 'hotprof', False):
        psp_host_srcs.append('psp_hot.c')
    for h in psp_host_srcs:
        stem = pathlib.Path(h).stem
        fl = [*game_flags, '-I', str(PSP_DIR / 'host')] if h == 'psp_main.c' else fast_flags(stem)
        units[f'host/{stem}'] = [PSP_DIR / 'host' / h, out / 'shims' / f'{stem}.ll', out / 'shims' / f'{stem}.o', fl, [], False]

    fp_cc = PSP_DIR / 'cmake' / 'psp-fp-cc.pl'

    # Objects are reused by source mtime: drop them all when the flags or a header change
    heads = [h for d in (PSP_DIR / 'host', PSP_DIR / 'include', PORT_DIR / 'include', PORT_DIR / 'shims', ROOT_DIR / 'include')
             for h in d.rglob('*.h')]
    stamp, sig = out / 'flags.txt', repr((game_flags, shim_flags, max(h.stat().st_mtime for h in heads)))
    if not stamp.exists() or stamp.read_text() != sig:
        for u in units.values():
            u[2].unlink(missing_ok=True)
        stamp.write_text(sig)

    def compile_one(item):
        src, ll, obj, flags, renames, is_game = item
        if not renames and ll.exists() and obj.exists():
            # not one compiled for adapters last time (step 4): its calls would stay on names this run never makes
            if min(obj.stat().st_mtime, ll.stat().st_mtime) >= src.stat().st_mtime and b'__as_' not in ll.read_bytes():
                return
        defs = [f'-D{k}={v}' for k, v in renames]
        use_fp = is_game or src.stem in ('host_math', 'guest_main')
        if use_fp:
            ll_fp = ll.with_suffix('.fp.ll')
            run([clang, *flags, *defs, '-Xclang', '-disable-llvm-passes', '-ffp-contract=off', '-S', '-emit-llvm', src, '-o', ll])
            run(['perl', fp_cc, '--rewrite', ll, ll_fp])
            run([clang, *MIPS_O32_FLAGS, *section_flags, '-O2', '-ffp-contract=off', '-c', ll_fp, '-o', obj])
        else:
            run([clang, *flags, *defs, '-S', '-emit-llvm', src, '-o', ll])
            run([clang, *MIPS_O32_FLAGS, *section_flags, '-O2', '-c', ll, '-o', obj])

    pool = concurrent.futures.ThreadPoolExecutor(os.cpu_count() or 4)
    list(pool.map(compile_one, units.values()))

    # 2. Compile newlib 1.9.0 single-precision libm (with psp-fp-cc.pl strict-FP pass)
    newlib_dir = PORT_DIR / 'third_party' / 'newlib' / 'newlib'
    libm_flags = [
        '-std=gnu89', '-w', '-O2', '-fno-builtin', '-fno-strict-aliasing', '-fwrapv',
        '-D__IEEE_LITTLE_ENDIAN', '-D_XOPEN_MODE',
        *MIPS_O32_FLAGS,
        '-I', str(newlib_dir / 'libm' / 'common'),
        '-isystem', str(newlib_dir / 'libc' / 'include'),
    ]
    libm_jobs = [
        (newlib_dir / 'libm' / rel, out / 'libm' / (pathlib.Path(rel).stem + '.o'))
        for rel in NEWLIB_LIBM_SRCS
    ] + [(PORT_DIR / 'game' / 'libm_errno.c', out / 'libm' / 'libm_errno.o')]

    def compile_libm(pair):
        src, obj = pair
        run(['perl', fp_cc, clang, *libm_flags, '-c', src, '-o', obj])

    list(pool.map(compile_libm, libm_jobs))
    libm_objs = [obj for _, obj in libm_jobs]

    # 3. Shim wins: game TUs defining a symbol also in shims/host get -D<name>=<name>__matched
    shim_objs = [u[2] for k, u in units.items() if k.startswith(('shim/', 'host/'))]
    shim_defs = nm_syms(llvm_nm, shim_objs, ['-gj', '-U'])
    dirty = []
    for k, u in units.items():
        if not u[5]:
            continue
        clash = sorted(nm_syms(llvm_nm, [u[2]], ['-gj', '-U']) & shim_defs)
        if clash:
            u[4] += [(n, f'{n}__matched') for n in clash]
            dirty.append(u)
    if dirty:
        print(f'psp_build: shim wins in {len(dirty)} game TUs')
        list(pool.map(compile_one, dirty))

    # 4. Signature adapters across LLVM IR (skip variadic, libc_o32, and self-calls in defining TU)
    all_defs, all_calls, unit_defs = {}, [], {}
    for k, u in units.items():
        if k == 'host/libc_o32':
            continue
        defs, calls = parse_ll_sigs(u[1].read_text())
        unit_defs[k] = set(defs.keys())
        for name, sig in defs.items():
            all_defs.setdefault(name, sig)
        for name, sigs in calls.items():
            for sig in sigs:
                all_calls.append((k, name, sig))

    adapters = {}
    adapt_dirty = set()
    for k, name, want in all_calls:
        if name in variadic or name not in all_defs or name in unit_defs.get(k, ()):
            continue
        have = all_defs[name]
        if have != want:
            new = f'{name}__as_{sig_code(want)}'
            adapters[new] = make_adapter(name, new, have, want)
            u = units[k]
            if not any(old == name for old, _ in u[4]):
                u[4].append((name, new))
                adapt_dirty.add(k)

    print(f'psp_build: {len(adapters)} signature adapters across {len(adapt_dirty)} objects')
    if adapt_dirty:
        list(pool.map(compile_one, [units[k] for k in sorted(adapt_dirty)]))

    decls = sorted({a[0] for a in adapters.values()})
    bodies = [a[1] for a in adapters.values()]
    (out / 'adapters.c').write_text('/* GENERATED by psp_build.py */\n' + '\n'.join(decls + bodies) + '\n')
    run([clang, *MIPS_O32_FLAGS, '-O2', '-w', '-c', out / 'adapters.c', '-o', out / 'adapters.o'])

    # 5. Guest image (.bss, 0 disc bytes) + relocations + holes
    all_objs = [u[2] for u in units.values()] + [out / 'adapters.o']
    defined_all = nm_syms(llvm_nm, all_objs + libm_objs, ['-gj', '-U'])

    # PSP sys/SDK defined symbols (do not stub these!)
    psp_libs = [
        pspdev / 'psp' / 'lib' / 'libc.a',
        pspdev / 'psp' / 'lib' / 'libm.a',
        pspdev / 'psp' / 'sdk' / 'lib' / 'libpspkernel.a',
        pspdev / 'psp' / 'sdk' / 'lib' / 'libpspuser.a',
        pspdev / 'psp' / 'sdk' / 'lib' / 'libpspdebug.a',
        pspdev / 'psp' / 'sdk' / 'lib' / 'libpspdisplay.a',
        pspdev / 'psp' / 'sdk' / 'lib' / 'libpspge.a',
        pspdev / 'psp' / 'sdk' / 'lib' / 'libpspctrl.a',
        pspdev / 'psp' / 'sdk' / 'lib' / 'libpsprtc.a',
        pspdev / 'psp' / 'sdk' / 'lib' / 'libpsppower.a',
        pspdev / 'psp' / 'sdk' / 'lib' / 'libpspaudio.a',
        pspdev / 'psp' / 'sdk' / 'lib' / 'libpsputility.a',
    ]
    libgcc = subprocess.run([str(pspdev / 'bin' / 'psp-gcc'), '-print-libgcc-file-name'],
                            capture_output=True, text=True, check=True).stdout.strip()
    psp_sys = nm_syms(psp_nm, [p for p in psp_libs if p.exists()] + [pathlib.Path(libgcc)], ['-g', '--defined-only'])
    psp_sys |= {
        'psp_log', 'psp_game_dir', 'psp_mem_report', 'psp_fseeko_shim',
        'psp_lseek_shim', 'psp_read_file_range', 'psp_mkdir_shim', 'psp_eboot_path',
        'port_asm_hole', 'port_guest_image', 'port_guest_image_init',
        'port_data_unresolved', '__dso_handle', '_gp',
        '__real_fseeko', '__real_lseek', '__real_fputs', '__real_fputc',
        '__real_puts', '__real_putchar',
        '__real_malloc', '__real_calloc', '__real_realloc', '__real_memalign', '__real_free',
        '__real_port_draw_triangle', '__real_port_draw_triangle_x',
        '__real___truncdfsf2',
        'vfpu_mat_mul', 'vfpu_mat_mul33', 'vfpu_mat_transpose',
        'vfpu_vec_dot', 'vfpu_vec_cross', 'vfpu_vec_normalize',
        'vfpu_vec_apply_mat', 'vfpu_vec_apply_mat33', 'vfpu_points', 'vfpu_vec_apply_mat_trans',
        'psp_disc_io_open', 'psp_disc_io_read', 'psp_disc_io_close', 'psp_disc_io_stats', 'psp_disc_io_run', 'psp_disc_io_wait',
        'psp_plat_init', 'psp_plat_exit_requested', 'psp_plat_suspended',
        'psp_plat_sleep_asked', 'psp_plat_woke', 'psp_plat_mark_main_done',
        'psp_plat_test_exit', 'psp_plat_ctrl_read', 'psp_plat_ctrl_peek',
        'psp_plat_local_time', 'psp_plat_system_time_us',
        'psp_plat_wait_vblank', 'psp_plat_vcount',
        'gu_blend', 'gu_draw', 'gu_teximage', 'gu_texscale', 'psp_gu_copy_image',
        'psp_gu_init', 'psp_gu_term', 'psp_gu_start', 'psp_gu_finish', 'psp_gu_sync',
        'psp_gu_swap_buffers', 'psp_gu_display', 'psp_gu_draw_buffer', 'psp_gu_disp_buffer',
        'psp_gu_depth_buffer', 'psp_gu_tex_mode', 'psp_gu_tex_func', 'psp_gu_tex_filter',
        'psp_gu_tex_wrap', 'psp_gu_tex_flush', 'psp_gu_clut_mode', 'psp_gu_clut_load',
        'psp_gu_alpha_func', 'psp_gu_depth_func', 'psp_gu_depth_mask',
        'psp_gu_enable', 'psp_gu_disable', 'psp_gu_get_memory',
        'psp_gu_curp', 'psp_gu_draws', 'psp_gu_kick', 'psp_gu_present_late',
        'psp_gu_present', 'psp_gu_present_vblank', 'psp_gu_present_wait', 'psp_gu_presenting',
        'psp_dcache_writeback_range', 'psp_dcache_writeback_invalidate_range',
        'psp_gu_offset', 'psp_gu_viewport', 'psp_gu_scissor', 'psp_gu_clear_color',
        'psp_gu_clear_depth', 'psp_gu_clear', 'psp_gu_color', 'psp_gu_shade_model',
        'psp_gu_depth_range', 'psp_gu_front_face', 'psp_gu_ambient_color',
        'psp_gu_set_dither_default', 'psp_gu_check_list', 'psp_gu_wait_vblank',
        'psp_audio_hw_start', 'psp_audio_hw_stop', 'psp_audio_hw_pause',
        'psp_audio_hw_delay', 'psp_audio_hw_is_paused', 'psp_audio_hw_lock', 'psp_audio_hw_unlock',
        'psp_audio_hw_set_volume', 'psp_audio_hw_get_stats', 'psp_audio_hw_report',
        'gu_set_matrix', 'gu_light', 'gu_light_color', 'gu_light_att', 'gu_light_mode',
        'gu_ambient', 'gu_material', 'gu_specular', 'gu_fog',
        'gu_tex_map_mode', 'gu_tex_proj_map_mode', 'gu_tex_env_color', 'gu_color_material',
        'gu_tex_offset', 'gu_tex_scale',
        'psp_gu_set_matrix', 'psp_gu_light_color', 'psp_gu_light_mode', 'psp_gu_ambient', 'psp_gu_emissive',
        'psp_gu_material', 'psp_gu_tex_map_mode', 'psp_gu_tex_proj_map_mode',
        'psp_gu_tex_env_color', 'psp_gu_color_material',
        'psp_save_load', 'psp_save_store', 'psp_save_delete',
        'psp_save_dialog_start', 'psp_save_dialog_frame', 'psp_save_dialog_result',
        'psp_save_dialog_selected_name', 'psp_save_last_param_size',
        'psp_save_get_icon', 'psp_save_get_fallback_icon', 'psp_save_set_detail', 'psp_save_exists',
        'psp_save_read_file', 'psp_save_read_raw', 'psp_save_keep_unreadable', 'psp_save_job', 'psp_save_job_busy',
        'psp_gu_present_drawn',
        '__real_NetworkModeMain', '__real_staff_roll01',
    }

    undef = nm_syms(llvm_nm, all_objs + libm_objs, ['-gj', '-u'])
    need = sorted(undef - defined_all - psp_sys)

    elf_path = ROOT_DIR / 'disc' / 'SLUS_202.46'
    sym_path = ROOT_DIR / 'config' / 'symbol_addrs.txt'
    elf_bytes, segs = data_init.load_elf(str(elf_path))
    symbols = guest_image.add_auto_data(data_init.load_symbols(str(sym_path)), need)

    aliases = {n for n in need if n in symbols and not symbols[n][1] and guest_image.LO <= symbols[n][0] < guest_image.HI}
    blob = guest_image.block(elf_bytes, segs)
    relocated = guest_image.relocations(str(ROOT_DIR), str(out))

    defined_data = nm_syms(llvm_nm, all_objs, ['-gj', '-U'])  # coarse; pointer_words checks against symbols
    # Filter to data symbols only using llvm-nm -U without -j
    data_def, data_static = set(), set()
    for i in range(0, len(all_objs), 200):
        r = subprocess.run([str(llvm_nm), '-U', *map(str, all_objs[i:i + 200])],
                           capture_output=True, text=True, check=True)
        for line in r.stdout.splitlines():
            p = line.split()
            if len(p) == 3:
                if p[1] in 'DRSBC':
                    data_def.add(p[2])
                elif p[1] in 'drsb':
                    data_static.add(p[2])

    calls, moved, unresolved = guest_image.pointer_words(blob, symbols, relocated, data_def, data_static)
    data_relocs = compute_data_relocs(blob, relocated, calls, moved, symbols)
    print(f'psp_build: guest_image: {len(aliases)} aliases, {len(data_relocs)} data relocs, '
          f'{len(calls)} calls, {len(moved)} moved, {len(unresolved)} unresolved')

    emit_bss_guest_image_s(out / 'guest_image.s', symbols, aliases, len(blob))
    run([clang, *MIPS_O32_FLAGS, '-c', out / 'guest_image.s', '-o', out / 'guest_image.o'])

    emit_psp_guest_fixups(out / 'guest_fixups.c', calls, moved, data_relocs, unresolved)
    run([clang, *MIPS_O32_FLAGS, '-O2', '-w', '-I', str(PSP_DIR / 'host'),
         '-I', str(ROOT_DIR / 'port' / 'include'), *psp_inc,
         '-c', out / 'guest_fixups.c', '-o', out / 'guest_fixups.o'])

    # Remaining undefined symbols after guest_image (including calls[] in guest_fixups.o) -> holes.c
    undef_fixups = nm_syms(llvm_nm, [out / 'guest_fixups.o'], ['-gj', '-u'])
    hole_need = sorted((set(need) | (undef_fixups - defined_all - psp_sys)) - aliases)
    sym_info = {}
    for line in sym_path.read_text().splitlines():
        m = re.match(r'(\w+)\s*=\s*0x([0-9A-Fa-f]+);\s*//(.*)', line)
        if m:
            sz = re.search(r'size:0x([0-9A-Fa-f]+)', m.group(3))
            sym_info[m.group(1)] = ('type:func' in m.group(3), int(sz.group(1), 16) if sz else 4)

    hole_lines = ['/* GENERATED by psp_build.py: INCLUDE_ASM holes and external data stubs. */',
                  'int port_asm_hole(const char *name);', '']
    nf = nd = 0
    for n in hole_need:
        is_func, sz = sym_info.get(n, (not re.match(r'D_[0-9A-F]{8}$', n), 4))
        if is_func:
            hole_lines.append(f'int {n}() {{ return port_asm_hole("{n}"); }}')
            nf += 1
        else:
            hole_lines.append(f'unsigned char {n}[0x{2 * sz:X}] __attribute__((aligned(16)));')
            nd += 1
    print(f'psp_build: {nf} function holes, {nd} data stubs')
    (out / 'holes.c').write_text('\n'.join(hole_lines) + '\n')
    run([clang, *MIPS_O32_FLAGS, '-O2', '-w', '-c', out / 'holes.c', '-o', out / 'holes.o'])

    # 6. Archive libraries (relative paths in @rsp so spaces in repo path don't break psp-ar)
    def make_archive(lib_path, objs):
        if lib_path.exists():
            lib_path.unlink()
        rsp = out / (lib_path.stem + '.rsp')
        rsp.write_text('\n'.join(str(p.relative_to(out)) for p in objs) + '\n')
        run([psp_ar, 'rcs', lib_path.name, f'@{rsp.name}'], cwd=out)

    game_objs = [u[2] for k, u in units.items() if k.startswith(('game/', 'helper/'))]
    make_archive(out / 'libcvs2_game.a', game_objs)
    make_archive(out / 'libcvs2_shims.a', shim_objs)
    make_archive(out / 'libcvs2_libm.a', libm_objs)


def parse_args(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', required=True)
    ap.add_argument('--clang', required=True)
    ap.add_argument('--pspdev', required=True)
    ap.add_argument('--heapmap', action='store_true')
    ap.add_argument('--function-sections', action='store_true')
    ap.add_argument('--hotprof', action='store_true', help='count calls per function (psp_hot.c, hot.txt)')
    return ap.parse_args(argv)


def main():
    args = parse_args()
    build_all(args)


if __name__ == '__main__':
    sys.exit(main())
