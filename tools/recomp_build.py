#!/usr/bin/env python3
"""Build probe and game against the already installed PS2Recomp runtime; no downloads.
Generated guest C++ and registration stay in ignored port/build/recomp.
"""
import platform
import argparse
import concurrent.futures
import pathlib
import re
import shlex
import ast
import subprocess
import time
from recomp_resume_patch import patch as patch_resume_labels
from recomp_libm_patch import patch as patch_libm

# main in config/symbol_addrs.txt; the guest entry must be in the generated set.
MAIN_ENTRY = 0x1450E0
GAME_CODE_END = 0x36B080  # config/cvs2.yaml .text end; higher analyzer entries are data
# The direct-call boundaries installed by init_thunks.cpp. Keep these as lookup
# forwarders so generated direct calls still reach the host override.
HLE_FORWARDERS = {
    0x124340, 0x124360, 0x125CC0, 0x128080, 0x134D00,
    0x135CD0, 0x1452A0, 0x2E0230, 0x2E0390,
}


import json
import sys
_SWITCH_LABELS = None
_LABELS_JSON = pathlib.Path(__file__).resolve().parents[1]/"port/build/recomp/switch_resume_labels.json"
def get_switch_labels():
    global _SWITCH_LABELS
    if _SWITCH_LABELS is None:
        p = _LABELS_JSON
        if p.exists():
            _SWITCH_LABELS = {int(k, 16): [int(x, 16) for x in v] for k, v in json.loads(p.read_text()).items()}
        else:
            _SWITCH_LABELS = {}
    return _SWITCH_LABELS

def resume_labels(path, entry):
    labels = {int(m, 16) for m in re.findall(r'case 0x([0-9a-f]+)u:', path.read_text())}
    labels.update(get_switch_labels().get(entry, []))
    return sorted(labels - {entry})


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--generated', type=pathlib.Path, help='existing zero-error generated output')
    ap.add_argument('--opt', choices=['0', '1', '2'], default='0',
                    help='-O level for generated code; non-zero builds into port/build/recomp-O<N> (P34)')
    ap.add_argument('--jobs', type=int, default=8)
    ap.add_argument('--coverage', action='store_true',
                    help='P65: record the first flip each generated body runs (CVS2_BOOT_COVERAGE=<file>); '
                         'builds into port/build/recomp-cov-O<N>')
    ap.add_argument('--out', type=pathlib.Path,
                    help='P98: build directory (default port/build/recomp, recomp-O<N> or recomp-cov-O<N>)')
    ap.add_argument('--labels', type=pathlib.Path,
                    help='P98: switch resume labels JSON (default port/build/recomp/switch_resume_labels.json)')
    ap.add_argument('--elf', type=pathlib.Path,
                    help='P98: guest ELF for the VU1 microprogram table (default build/SLUS_202.46.elf)')
    args = ap.parse_args()
    root = pathlib.Path(__file__).resolve().parents[1]
    global _LABELS_JSON
    if args.labels:
        _LABELS_JSON = args.labels.resolve()
    upstream = root/'tools/compilers/ps2recomp'
    build = upstream/'out'
    output = root/('port/build/recomp' if args.opt == '0' else 'port/build/recomp-O' + args.opt)
    if args.coverage:
        output = root/('port/build/recomp-cov-O' + args.opt)
    if args.out:
        output = args.out.resolve()
    output.mkdir(parents=True, exist_ok=True)
    commands = subprocess.check_output(['ninja', '-C', str(build), '-t', 'commands', 'ps2EntryRunner'], text=True).splitlines()
    link = shlex.split(next(c for c in commands if '-o ps2xRuntime/ps2EntryRunner ' in c))
    # Reuse this installed runtime's exact transitive libraries, without configuring/fetching.
    libs = link[link.index('ps2xRuntime/libps2_runtime.a'):]
    if '&&' in libs:
        libs = libs[:libs.index('&&')]
    flags = ['-std=c++20', '-O' + args.opt]
    dirs = [upstream/'ps2xRuntime/include', upstream/'ps2xRuntime/src/lib/Kernel', upstream/'ps2xIOP/include']
    if platform.machine().lower() in ('arm64', 'aarch64'):  # x86 hosts use the real SSE intrinsics
        flags.append('-DUSE_SSE2NEON')
        dirs.append(build/'_deps/sse2neon-src')
    for directory in dirs + [root/'port/recomp', root/'port/include']:
        flags += ['-I', str(directory)]
    try:
        sdl_cflags = shlex.split(subprocess.check_output(['pkg-config', '--cflags', 'sdl3'], text=True))
    except Exception:
        sdl_cflags = []
    sources = [root/'port/recomp'/n for n in ['override_abi.cpp', 'guest_bootstrap.cpp', 'init_thunks.cpp', 'probe.cpp', 'game_config.cpp', 'plugins.cpp', 'gs_raster.cpp', 'gs_gpu.cpp', 'sound_hle.cpp', 'native_bodies.cpp', 'vu1_trace.cpp', 'vu1_native.cpp', 'frame_pacing.cpp', 'disc_image.cpp', 'sha256.cpp', 'texpack.cpp', 'png_read.cpp']]
    # P85: tools/recomp_native_bodies.py output (table for native_bodies.cpp, objects linked into the probe)
    native_dir = root/'port/build/native-bodies'
    native_objects = [l for l in (native_dir/'objects.txt').read_text().splitlines() if l] if (native_dir/'objects.txt').exists() else []
    # P92: tools/recomp_vu1_native.py output (native VU1 microprograms, included by vu1_native.cpp)
    vu1_dir = root/'port/build/vu1-native'
    vu1_inc = vu1_dir/'vu1_programs.inc'
    vu1_tool = root/'tools/recomp_vu1_native.py'
    vu1_elf = args.elf.resolve() if args.elf else root/'build/SLUS_202.46.elf'
    if vu1_elf.exists() and (not vu1_inc.exists() or vu1_inc.stat().st_mtime < vu1_tool.stat().st_mtime):
        subprocess.run([sys.executable, str(vu1_tool), str(vu1_elf), '--out', str(vu1_inc)], check=True)
    entries = []
    forwarders = []
    if args.generated:
        generated = args.generated.resolve()
        labels_json = _LABELS_JSON
        if not labels_json.exists():  # P62: rebuilt from the ELF + generated ranges (tools/recomp_switch_labels.py)
            labels_json.parent.mkdir(parents=True, exist_ok=True)
            subprocess.run([sys.executable, str(root/'tools/recomp_switch_labels.py'), '--generated', str(generated),
                            '--out', str(labels_json), *(['--elf', str(args.elf.resolve())] if args.elf else [])],
                           check=True)
            global _SWITCH_LABELS
            _SWITCH_LABELS = None
        patch_resume_labels(generated, labels_json)  # P35, idempotent
        patch_libm(generated)  # P41: soft-double libm ABI for analyzer-stubbed cos/sin/..., idempotent
        files = {}
        for path in generated.glob('*_0x*.cpp'):
            try:
                address = int(path.stem.rsplit('_0x', 1)[1], 16)
            except (IndexError, ValueError):
                continue
            if address < GAME_CODE_END:
                if address in files:
                    raise ValueError(f'duplicate generated address 0x{address:08X}')
                files[address] = path
        if MAIN_ENTRY not in files:
            raise ValueError('main missing from generated game bodies')
        if not HLE_FORWARDERS <= files.keys():
            raise ValueError(f'missing HLE forwarders: {sorted(HLE_FORWARDERS - files.keys())}')
        for address, path in sorted(files.items()):
            if address in HLE_FORWARDERS:
                forwarders.append((address, path.stem))
            else:
                sources.append(path)
                entries.append((address, path.stem))
        flags += ['-I', str(generated)]
    registration = output/'register.cpp'
    text = ('#include "override_abi.h"\n' + ''.join(
        f'void {n}(uint8_t*, R5900Context*, PS2Runtime*);\n' for a, n in entries) +
        ''.join(f'void {n}(uint8_t *ram, R5900Context *c, PS2Runtime *rt) {{\n'
                f'auto fn=rt->lookupFunction(0x{a:x}); if (!fn) throw cvs2::recomp::Unimplemented(0x{a:x}, "{n}");\n'
                'fn(ram,c,rt); }\n' for a,n in forwarders) +
        'void cvs2_register_closure(PS2Runtime &rt) {\n' + ''.join(
        f'rt.replaceFunction(0x{r:x}, {n});\n' for a, n in entries for r in resume_labels(files[a], a)) + ''.join(
        f'rt.replaceFunction(0x{a:x}, {n});\n' for a, n in entries) + '}\n')
    if not registration.exists() or registration.read_text() != text:  # keep its mtime: no rebuild
        registration.write_text(text)
    sources.append(registration)
    # Runtime/generated headers count as dependencies of every object (newest mtime, once).
    include_dirs = [pathlib.Path(flags[i + 1]) for i, f in enumerate(flags) if f == '-I']
    def newest_headers(directories):
        return max((h.stat().st_mtime for d in directories if d.is_dir()
                    for h in d.rglob('*') if h.suffix in ('.h', '.hpp', '.inl')), default=0)
    # Generated bodies include runtime and generated headers; a host-only header must not
    # invalidate the entire 13k-body closure.
    generated_headers = newest_headers(dirs + ([generated] if args.generated else []))
    host_headers = newest_headers(include_dirs)
    try:
        build_rev = subprocess.run(['git', 'rev-parse', '--short', 'HEAD'], cwd=root, capture_output=True, text=True).stdout.strip() or 'unknown'
        if subprocess.run(['git', 'diff', '--quiet', 'HEAD', '--', 'port'], cwd=root).returncode: build_rev += '-dirty'
    except OSError:
        build_rev = 'unknown'
    def compile_one(source, game=False):
        obj = output/('game.o' if game else source.stem+'.o')
        # P51: the GS raster backend is host code on the hot path; always optimise it (output does not depend on -O).
        source_flags = flags + (['-O2'] if source.name in ('gs_raster.cpp', 'gs_gpu.cpp', 'vu1_native.cpp') else [])
        if source.name in ('game_config.cpp', 'gs_gpu.cpp'):   # gs_gpu.cpp: render scale fit reads the display (P143)
            source_flags += sdl_cflags
        if game:
            source_flags += ['-DCVS2_GAME']
        if source.name == 'probe.cpp':  # P102: crash and freeze reports name the build
            source_flags += [f'-DCVS2_BUILD_REV="{build_rev}"']
        if source.name == 'native_bodies.cpp':  # P85: per-file include of the generated table only
            source_flags = source_flags + ['-I', str(native_dir)]
        if source.name == 'vu1_native.cpp':  # P92: generated programs; VU float order as the stock core (no -ffast-math)
            source_flags = source_flags + ['-I', str(vu1_dir)]
        if args.generated and source.parent == generated:  # P07: EE FPU rounding (port/recomp/ee_fpu.h)
            source_flags = source_flags + ['-include', str(root/'port/recomp/ee_fpu.h'), '-frounding-math', '-ffp-contract=off']
            if args.coverage:  # P65: generated PS_LOG_ENTRY hook, see port/tools/boot_coverage.h
                source_flags = source_flags + ['-DPS2_FUNCTION_LOG_TRACKER', '-include', str(root/'port/tools/boot_coverage.h')]
        cmd = ['c++', *source_flags, '-c', str(source), '-o', str(obj)]
        stamp = obj.with_suffix('.flags')
        signature = repr(source_flags)
        dependencies = [source, root/'port/recomp/override_abi.h', root/'port/recomp/guest_bootstrap.h', root/'port/recomp/ee_fpu.h']
        if source.name == 'native_bodies.cpp' and (native_dir/'native_bodies_table.inc').exists():
            dependencies.append(native_dir/'native_bodies_table.inc')
        if source.name == 'vu1_native.cpp':
            dependencies += [root/'port/recomp/vu1_native_ops.h', root/'port/recomp/vu1_native.h'] + ([vu1_inc] if vu1_inc.exists() else [])
        if args.coverage:
            dependencies.append(root/'port/tools/boot_coverage.h')
        header_time = generated_headers if args.generated and source.parent == generated else host_headers
        previous_flags = ast.literal_eval(stamp.read_text()) if stamp.exists() else []
        compatible_flags = previous_flags == source_flags
        if args.generated and source.parent == generated:
            # A previous build may have added SDL's host-only include path to every
            # generated compile command; it cannot change guest source semantics.
            compatible_flags = compatible_flags or [f for f in previous_flags if f not in sdl_cflags] == source_flags
        if (obj.exists() and stamp.exists() and compatible_flags
                and obj.stat().st_mtime >= max(header_time, *(p.stat().st_mtime for p in dependencies))):
            return str(obj)
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode:
            raise RuntimeError(f'{source.name}:\n{r.stderr[-4000:]}')
        stamp.write_text(signature)
        return str(obj)
    compile_start = time.monotonic()
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        tasks = [pool.submit(compile_one, source) for source in sources]
        game_task = pool.submit(compile_one, root/'port/recomp/probe.cpp', True)
        objects = [task.result() for task in tasks]
        game_object = game_task.result()
    compile_seconds = time.monotonic() - compile_start
    sdl_libs = []
    try:
        sdl_libs = shlex.split(subprocess.check_output(['pkg-config', '--libs', 'sdl3'], text=True))   # P62: shims use SDL3
    except Exception:
        pass
    link_seconds = {}
    for name, selected in [('probe', objects), ('cvs2', [game_object if source.name == 'probe.cpp' else obj for source, obj in zip(sources, objects)])]:
        executable = output/name
        rsp = output/(name+'.rsp')
        rsp.write_text(' '.join(shlex.quote(str(o)) for o in selected + native_objects))
        link_start = time.monotonic()
        linked = subprocess.run(['c++', f'@{rsp}', str(root/'port/build/libport_shims.a'), *libs, *sdl_libs,
                        *([] if platform.system() == 'Darwin' else ['-lcrypto']), '-lz', '-o', str(executable)], cwd=build, capture_output=True, text=True)
        if linked.returncode:
            raise SystemExit(linked.stderr[-6000:])
        link_seconds[name] = time.monotonic() - link_start
    print(f'Built {output}/probe and cvs2: {len(entries)} guest bodies, {len(forwarders)} boundary forwarders, '
          f'{len(native_objects)} native bodies (P85)')
    print(f'Compile {compile_seconds:.1f}s; link probe {link_seconds["probe"]:.1f}s, '
          f'cvs2 {link_seconds["cvs2"]:.1f}s; probe {((output/"probe").stat().st_size / 1048576):.1f} MiB')


if __name__ == '__main__':
    main()
