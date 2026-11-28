#!/usr/bin/env python3
"""P158: native (wasm32 boot slice) against recomp parity.

  trace NATIVE.csv RECOMP.csv      per-flip state hashes (boot_slice PORT_BOOT_STATE_HASH against the probe's
                                   CVS2_PROBE_STATE_HASH): best flip offset, then every field's first difference
                                   and the runs where it differs
  ram NATIVE.ram RECOMP.ram        the data block 0x37C780-0x56B300 of one flip, native image (boot_slice
                                   PORT_BOOT_RAMDUMP) against the probe's 32 MB CVS2_PROBE_RAMDUMP; differences by
                                   symbol. --fixups/--init turn native function table indices back into PS2 addresses.

Classes of a differing word: func (the native value is the table index of the function the recomp word names, or
the host address of a symbol the host defines where the recomp word points at its PS2 copy: equal), heap (both values are pointers outside the block: allocator addresses differ by design, not compared),
data (anything else: a real difference). Data words are what needs a cause.
"""
import argparse, bisect, csv, re, struct, subprocess, sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import data_init  # noqa: E402

LO, HI = 0x37C780, 0x56B300
STATE = ("sys_mode", "fight_nodes", "sys_hash", "plw0_hash", "plw1_hash")


def read_trace(path):
    with open(path, newline="") as f:
        return {int(r["flip"]): r for r in csv.DictReader(f)}


def runs(flips):
    out, start, last = [], None, None
    for f in flips:
        if start is None:
            start = last = f
        elif f == last + 1:
            last = f
        else:
            out.append((start, last))
            start = last = f
    if start is not None:
        out.append((start, last))
    return out


def trace(args):
    nat, rec = read_trace(args.native), read_trace(args.recomp)
    best = None
    for d in range(-args.window, args.window + 1):
        same = sum(1 for n, r in rec.items() for k in STATE if n + d in nat and nat[n + d][k] == r[k])
        if best is None or same > best[1]:
            best = (d, same)
    d = best[0]
    common = sorted(n for n in rec if n + d in nat)
    print("native %d rows, recomp %d rows; offset native = recomp %+d (%d of %d fields equal)"
          % (len(nat), len(rec), d, best[1], len(common) * len(STATE)))
    for key in STATE:
        bad = [n for n in common if nat[n + d][key] != rec[n][key]]
        if not bad:
            print("  %-11s equal on every flip" % key)
            continue
        rs = runs(bad)
        shown = ", ".join("%d-%d" % r if r[0] != r[1] else "%d" % r[0] for r in rs[:args.runs])
        print("  %-11s differs on %d flips, first %d (native %s, recomp %s); runs: %s%s"
              % (key, len(bad), bad[0], nat[bad[0] + d][key], rec[bad[0]][key], shown,
                 " ..." if len(rs) > args.runs else ""))


def function_map(fixups, init, symbols):
    """native table index -> PS2 address, from guest_fixups.c calls[] and the native start-up image."""
    out = {}
    for at, name in re.findall(r"\{0x([0-9A-F]+), (\w+)\}", Path(fixups).read_text()):
        at = int(at, 16)
        if name not in symbols:
            continue
        index = struct.unpack_from("<I", init, at - LO)[0]
        if index:
            out[index] = symbols[name][0]
    return out


def table_map(wasm, symbols, objdump="wasm-objdump"):
    """native table index -> PS2 address for every function in the module's table (wabt's wasm-objdump; names
    carry Emscripten's byn$fpcast-emu$ prefix, and a shim-win matched body its __matched suffix)."""
    text = subprocess.run([objdump, "-x", "-j", "Elem", str(wasm)], capture_output=True, text=True, check=True).stdout
    out = {}
    for index, name in re.findall(r"elem\[(\d+)\] = ref\.func:\d+ <([^>]+)>", text):
        name = name.split("$")[-1]
        for n in (name, name.replace("__matched", "")):
            if n in symbols and symbols[n][1]:
                out[int(index)] = symbols[n][0]
                break
    return out


def shadow_map(path):
    """[(live, size, at)] from boot_slice's prefix_shadows.txt: where the host keeps each block symbol it defines."""
    out = []
    for line in Path(path).read_text().splitlines():
        at, size, live = (int(x, 16) for x in line.split())
        out.append((live, size, at))
    return out


def symbol_index(symbols):
    data = sorted((a, s or 0, n) for n, (a, f, s) in symbols.items() if not f and LO <= a < HI)
    return data, [a for a, _, _ in data]


SECTION = re.compile(r"^ \.(?:s?data|s?bss|rodata)\S*\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+build/\S*/(\w+?)(?:\.\w+)*\.o", re.M)


def tu_ranges(map_path):
    """[(start, end, tu)] of the build map's data sections inside the block."""
    out = []
    for a, n, tu in SECTION.findall(Path(map_path).read_text()):
        a, n = int(a, 16), int(n, 16)
        if n and LO <= a < HI:
            out.append((a, a + n, tu))
    return sorted(out)


def tu_of(address, ranges, starts):
    i = bisect.bisect_right(starts, address) - 1
    return ranges[i][2] if i >= 0 and address < ranges[i][1] else "?"


def owner(address, data, starts):
    i = bisect.bisect_right(starts, address) - 1
    if i < 0:
        return "?", 0
    a, size, name = data[i]
    if size and address >= a + size:
        return "%s+end" % name, address - a
    return name, address - a


def ram(args):
    symbols = data_init.load_symbols(args.symbols)
    nat = Path(args.native).read_bytes()
    rec = Path(args.recomp).read_bytes()
    if len(nat) != HI - LO:
        sys.exit("parity: %s is %d bytes, not the block" % (args.native, len(nat)))
    rec = rec[LO:HI]
    fmap = function_map(args.fixups, Path(args.init).read_bytes(), symbols) if args.fixups else {}
    if args.wasm:
        fmap.update(table_map(args.wasm, symbols, args.wasm_objdump))
    shadows = shadow_map(args.shadows) if args.shadows else []

    def moved(nv, rv):
        return any(live <= nv < live + size and rv == at + nv - live for live, size, at in shadows)
    data, starts = symbol_index(symbols)
    ranges = tu_ranges(args.map) if args.map else []
    rstarts = [r[0] for r in ranges]
    game = set(subprocess.run([sys.executable, str(Path(__file__).with_name("game_tus.py"))], capture_output=True,
                              text=True, check=True).stdout.split()) if args.map else set()
    per = {}
    for off in range(0, HI - LO, 4):
        a, b = nat[off:off + 4], rec[off:off + 4]
        if a == b:
            continue
        nv, rv = struct.unpack("<I", a)[0], struct.unpack("<I", b)[0]
        if fmap.get(nv) == rv or moved(nv, rv):
            cls = "func"
        elif nv >= HI and rv >= HI and nv < 0x8000000 and rv < 0x2000000:
            cls = "heap"
        else:
            cls = "data"
        name, rel = owner(LO + off, data, starts)
        tu = tu_of(LO + off, ranges, rstarts) if ranges else "?"
        e = per.setdefault(name, {"func": 0, "heap": 0, "data": 0, "first": [], "tu": tu,
                                  "game": tu in game if ranges else True})
        e[cls] += 1
        if cls == "data" and len(e["first"]) < args.show:
            e["first"].append("+0x%X n=%08x r=%08x" % (rel, nv, rv))
    totals = {c: sum(e[c] for e in per.values()) for c in ("func", "heap", "data")}
    print("%s: %d symbols differ; words func/moved %d (equal), heap %d (not compared), data %d"
          % (Path(args.native).name, len(per), totals["func"], totals["heap"], totals["data"]))
    if ranges:   # data of library TUs and unowned splat data: the host keeps that state in its shims
        other = [e for e in per.values() if not e["game"] and e["data"]]
        print("  outside game TUs: %d symbols, %d data words (shim-owned state, listed with --all)"
              % (len(other), sum(e["data"] for e in other)))
    for name, e in sorted(per.items(), key=lambda kv: -kv[1]["data"]):
        if (e["data"] and e["game"]) or args.all:
            print("  %-30s %-14s data %4d heap %4d func %4d  %s" % (name, e["tu"], e["data"], e["heap"], e["func"],
                                                                 "; ".join(e["first"])))


ADAPTER = re.compile(r"(\w[\w ]*?) (\w+)__as_(\w+)\(([^)]*)\) \{ (?:HIT\(\"\w+\"\); )?(.*) \}$")


def adapter_kinds(line):
    """(name, [kinds]) of one adapters.txt line; kinds say where the host can differ from the PS2 call."""
    m = ADAPTER.match(line)
    if not m:
        return None, ["unparsed"]
    ret, name, _sig, params, body = m.groups()
    call = re.search(r"\b%s\(([^)]*)\)" % re.escape(name), body)
    args = [a.strip() for a in call.group(1).split(",")] if call and call.group(1).strip() else []
    given = [p.split()[-1] for p in params.split(",")] if params.strip() not in ("", "void") else []
    kinds = []
    if body.endswith("return 0;"):
        kinds.append("result-0")          # the caller reads a value the definition does not return
    if "0" in args:
        kinds.append("arg-0")             # the definition reads an argument the caller did not pass
    if len([a for a in args if a != "0"]) < len(given):
        kinds.append("args-dropped")      # the caller passed more than the definition reads: harmless
    used = [a for a in args if a != "0"]
    if used != sorted(used, key=lambda a: int(a[1:])):
        kinds.append("reordered")         # int and float arguments matched per register file
    if "long long" in line or "double" in line:
        kinds.append("widened")
    return name, kinds or ["same"]


def result_reads(objs, names, objdump):
    """{adapter: [where the 0 is used]} for result-0 adapters. A call followed by drop discards the 0. A call whose
    result the enclosing function returns (return/end next) forwards it: that function's own direct call sites are
    checked the same way (an indirect call through a table is reported as `name(indirect?)` only when no direct
    caller exists). Anything else reads the 0 (conservative)."""
    calls = {}      # callee -> [(object, enclosing function, next instruction, offset)]
    for obj in objs:
        text = subprocess.run([objdump, "-d", "-r", str(obj)], capture_output=True, text=True).stdout.splitlines()
        func = "?"
        for i, line in enumerate(text):
            f = re.match(r"^[0-9a-f]+ <(\S+)>:", line)
            if f:
                func = f.group(1)
                continue
            m = re.search(r"R_WASM_FUNCTION_INDEX_LEB\s+(\S+)\+0", line)
            if not m or i == 0 or "call" not in text[i - 1]:
                continue
            nxt = text[i + 1].split("\t")[-1].strip() if i + 1 < len(text) else ""
            calls.setdefault(m.group(1), []).append((Path(obj).stem, func, nxt, text[i - 1].split(":")[0].strip()))
    out = {}
    for name in names:
        bad, todo, seen = [], [name], set()
        while todo:
            callee = todo.pop()
            if callee in seen:
                continue
            seen.add(callee)
            sites = calls.get(callee, [])
            if callee != name and not sites:
                bad.append("%s(indirect?)" % callee)
            for obj, func, nxt, off in sites:
                if nxt == "drop":
                    continue
                if nxt in ("return", "end"):
                    todo.append(func)
                else:
                    bad.append("%s:%s@%s" % (obj, func, off))
        out[name] = bad
    return out


def adapters(args):
    lines = {}
    for line in Path(args.adapters).read_text().splitlines():
        m = re.match(r"[\w ]*? (\w+__as_\w+)\(", line)
        if m:
            lines[m.group(1)] = line
    used = []
    for line in Path(args.used).read_text().splitlines():
        frame, new = line.split()
        used.append((int(frame), new))
    by_kind = {}
    for frame, new in used:
        _, kinds = adapter_kinds(lines.get(new, ""))
        for k in kinds:
            by_kind.setdefault(k, []).append((frame, new))
    print("%d of %d adapters called" % (len(used), len(lines)))
    for k in ("result-0", "arg-0", "widened", "reordered", "args-dropped", "same", "unparsed"):
        if k in by_kind:
            print("  %-12s %d" % (k, len(by_kind[k])))
    reads = {}
    if args.objs:
        objs = sorted(Path(args.objs).glob("game/*.o")) + sorted(Path(args.objs).glob("shims/*.o")) + \
            sorted(Path(args.objs).glob("*.o"))
        reads = result_reads(objs, {n for _, n in by_kind.get("result-0", [])}, args.objdump)
        bad = {n: r for n, r in reads.items() if r}
        print("  result-0 whose caller uses the 0: %d of %d%s" % (len(bad), len(reads),
              "".join("\n    %s: %s" % (n, " ".join(r)) for n, r in sorted(bad.items()))))
    if args.list:
        for frame, new in used:
            note = (" (result read)" if reads.get(new) else " (result dropped)") if new in reads else ""
            print("%5d %-60s %s%s" % (frame, new, ",".join(adapter_kinds(lines.get(new, ""))[1]), note))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    t = sub.add_parser("trace")
    t.add_argument("native")
    t.add_argument("recomp")
    t.add_argument("--window", type=int, default=3)
    t.add_argument("--runs", type=int, default=8)
    t.set_defaults(fn=trace)
    r = sub.add_parser("ram")
    r.add_argument("native")
    r.add_argument("recomp")
    r.add_argument("--symbols", default=str(Path(__file__).resolve().parents[2] / "config/symbol_addrs.txt"))
    r.add_argument("--fixups", help="guest_fixups.c of the wasm build")
    r.add_argument("--init", help="the native prefix_init.ram (with --fixups)")
    r.add_argument("--wasm", help="boot_slice.wasm: every function table index (wabt wasm-objdump)")
    r.add_argument("--wasm-objdump", default="wasm-objdump")
    r.add_argument("--shadows", help="the native prefix_shadows.txt: pointers to host-defined block symbols")
    r.add_argument("--map", help="build/SLUS_202.46.map: list only data of game TUs (game_tus.py)")
    r.add_argument("--show", type=int, default=3)
    r.add_argument("--all", action="store_true", help="also list symbols whose only differences are func/heap")
    r.set_defaults(fn=ram)
    a = sub.add_parser("adapters", help="classify the adapters a run called (boot_slice PORT_BOOT_ADAPTERS)")
    a.add_argument("used")
    a.add_argument("adapters", help="adapters.txt of the wasm build")
    a.add_argument("--list", action="store_true")
    a.add_argument("--objs", help="the wasm build directory: check whether callers of result-0 adapters use the 0")
    a.add_argument("--objdump", default="llvm-objdump", help="Emscripten's llvm-objdump (em-config LLVM_ROOT)")
    a.set_defaults(fn=adapters)
    args = ap.parse_args()
    if args.cmd == "ram" and bool(args.fixups) != bool(args.init):
        ap.error("--fixups and --init go together")
    args.fn(args)


if __name__ == "__main__":
    main()
