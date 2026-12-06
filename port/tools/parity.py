#!/usr/bin/env python3
"""P158: the native game (wasm32 boot slice) against a parity baseline.

  trace NATIVE.csv BASE.csv        per-flip state hashes (boot_slice PORT_BOOT_STATE_HASH against the baseline's
                                   trace, same columns): best flip offset, then every field's first difference
                                   and the runs where it differs
  ram NATIVE.ram BASE.ram          the data block 0x37C780-0x56B300 of one flip, native image (boot_slice
                                   PORT_BOOT_RAMDUMP) against the baseline's 32 MB PS2 RAM image (the recomp's dumps);
                                   differences by symbol. --fixups/--init turn native function table indices back into
                                   PS2 addresses.

Classes of a differing word: func (the native value is the table index of the function the baseline word names, or
the host address of a symbol the host defines where the baseline word points at its PS2 copy: equal), heap (both values are pointers outside the block: allocator addresses differ by design, not compared),
data (anything else: a real difference). Data words are what needs a cause.

P200: the reference is a frozen baseline (port/tools/parity_baseline.py, try/parity_baseline/<entry>/), recorded from
the recomp before P202 removed it or re-recorded from the native build. Also:
  sound NATIVE.log BASE.log        sdRequestN sequences (code, id, pan, prio, flip) and BGM starts, aligned (events one
                                   side lacks, events at another flip; allow rules per event flip), with PCM RMS per
                                   200-flip window when --pcm NATIVE.pcm BASE.pcm are given
  frame NATIVE.ppm BASE.png|ppm    pixels differing by more than --tol in any channel
--allow FILE --entry NAME (every command): differences the allow list accepts for that baseline entry are counted
apart; --strict exits 1 when any other difference remains. Allow list lines (port/tools/parity_allow.txt):
  ENTRY CHECK SELECTOR REASON...   CHECK trace: FIELD|*@FROM-[TO]; ram: SYMBOL; sound: req|bgm|rms|*@FROM-[TO];
                                   frame: FLIP|last<=PIXELS. ENTRY may end in * (modes/*). REASON is required.
"""
import argparse, bisect, csv, difflib, fnmatch, math, re, struct, subprocess, sys, zlib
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


class Allow:
    """Allow-list rules of one baseline entry (P200)."""
    def __init__(self, path=None, entry=None):
        self.rules = []
        if not path or not entry:
            return
        for n, line in enumerate(Path(path).read_text().splitlines(), 1):
            line = line.strip()
            if not line or line.startswith("#"):
                continue
            parts = line.split(None, 3)
            if len(parts) < 4:
                sys.exit("parity: %s:%d: ENTRY CHECK SELECTOR REASON (a reason is required)" % (path, n))
            if fnmatch.fnmatchcase(entry, parts[0]):
                self.rules.append((parts[1], parts[2], parts[3]))

    @staticmethod
    def _range(sel):
        what, _, span = sel.partition("@")
        lo, _, hi = span.partition("-")
        return what, int(lo) if lo else 0, int(hi) if hi else 1 << 62

    def flips(self, check, key, flip):
        for c, sel, reason in self.rules:
            if c == check:
                what, lo, hi = self._range(sel)
                if what in (key, "*") and lo <= flip <= hi:
                    return reason
        return None

    def symbol(self, name):
        return next((r for c, sel, r in self.rules if c == "ram" and fnmatch.fnmatchcase(name, sel)), None)

    def frame(self, name, pixels):
        for c, sel, reason in self.rules:
            if c == "frame":
                what, _, most = sel.partition("<=")
                if what == name and pixels <= int(most or 0):
                    return reason
        return None


def allow_of(args):
    return Allow(getattr(args, "allow", None), getattr(args, "entry", None))


def verdict(args, open_diffs, allowed):
    """--strict: 1 when a difference no allow rule accepts remains."""
    if getattr(args, "allow", None):
        print("allowed %d, not allowed %d" % (allowed, open_diffs))
    if getattr(args, "strict", False) and open_diffs:
        print("parity: FAIL (%d differences not in the allow list)" % open_diffs)
        return 1
    return 0


def trace(args):
    nat, rec = read_trace(args.native), read_trace(args.ref)
    best = None
    for d in range(-args.window, args.window + 1):
        same = sum(1 for n, r in rec.items() for k in STATE if n + d in nat and nat[n + d][k] == r[k])
        if best is None or same > best[1]:
            best = (d, same)
    d = best[0]
    common = sorted(n for n in rec if n + d in nat)
    print("native %d rows, baseline %d rows; offset native = baseline %+d (%d of %d fields equal)"
          % (len(nat), len(rec), d, best[1], len(common) * len(STATE)))
    allow, open_diffs, allowed = allow_of(args), 0, 0
    for key in STATE:
        bad = [n for n in common if nat[n + d][key] != rec[n][key]]
        ok = [n for n in bad if allow.flips("trace", key, n)]
        allowed += len(ok)
        open_diffs += len(bad) - len(ok)
        if not bad:
            print("  %-11s equal on every flip" % key)
            continue
        rs = runs(bad)
        shown = ", ".join("%d-%d" % r if r[0] != r[1] else "%d" % r[0] for r in rs[:args.runs])
        print("  %-11s differs on %d flips, first %d (native %s, baseline %s); runs: %s%s"
              % (key, len(bad), bad[0], nat[bad[0] + d][key], rec[bad[0]][key], shown,
                 " ..." if len(rs) > args.runs else ""))
        if ok:
            print("  %-11s %d of them allowed: %s" % ("", len(ok), allow.flips("trace", key, ok[0])))
    missing = [n for n in rec if n + d not in nat]
    if missing and getattr(args, "allow", None):
        reason = allow.flips("trace", "rows", missing[0])
        print("  rows        %d baseline flips the native run lacks, from %d%s"
              % (len(missing), missing[0], " (allowed: %s)" % reason if reason else ""))
        if reason:
            allowed += 1
        else:
            open_diffs += 1
    return verdict(args, open_diffs, allowed)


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
    rec = Path(args.ref).read_bytes()
    if len(nat) != HI - LO:
        sys.exit("parity: %s is %d bytes, not the block" % (args.native, len(nat)))
    rec = rec if len(rec) == HI - LO else rec[LO:HI]   # a native baseline holds the block only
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
    allow, open_diffs, allowed = allow_of(args), 0, 0
    for name, e in sorted(per.items(), key=lambda kv: -kv[1]["data"]):
        if (e["data"] and e["game"]) or args.all:
            reason = allow.symbol(name) if e["data"] and e["game"] else None
            print("  %-30s %-14s data %4d heap %4d func %4d  %s%s" % (name, e["tu"], e["data"], e["heap"], e["func"],
                                                                   "; ".join(e["first"]),
                                                                   "  [allowed: %s]" % reason if reason else ""))
            if e["data"] and e["game"]:
                if reason:
                    allowed += 1
                else:
                    open_diffs += 1
    return verdict(args, open_diffs, allowed)


REQ = re.compile(r"^\[snd\] req code (\S+) id (\S+) pan (-?\d+) prio (-?\d+) flip (\d+)")
BGM = re.compile(r"^\[snd\] bgm start (-?\d+) flip (\d+)")
FLIP_RATE = 48000 * 1001 / 60000      # frames a flip (host_snd.c, the probe's CVS2_SND_CAPTURE)


def sound_events(path):
    req, bgm = [], []
    for line in Path(path).read_text(errors="replace").splitlines():
        m = REQ.match(line)
        if m:
            req.append((m.group(1), m.group(2), int(m.group(3)), int(m.group(4)), int(m.group(5))))
        m = BGM.match(line)
        if m:
            bgm.append((int(m.group(1)), int(m.group(2))))
    return req, bgm


def rms_windows(path, window):
    data = Path(path).read_bytes()
    per = int(round(window * FLIP_RATE)) * 4
    out = []
    for at in range(0, len(data) - 3, per):
        block = data[at:at + per]
        n = len(block) // 2
        vals = struct.unpack("<%dh" % n, block[:n * 2])
        out.append(math.sqrt(sum(v * v for v in vals) / n) if n else 0.0)
    return out


def sound(args):
    nr, nb = sound_events(args.native)
    rr, rb = sound_events(args.ref)
    allow, open_diffs, allowed = allow_of(args), 0, 0

    def compare(kind, nat, rec, flip_of, show):
        """Align the two sequences on the event without its flip (difflib), then list events only one side has and
        matched events at another flip; each is allowed or not by its flip (the baseline's, or the native's when only
        the native run has it)."""
        nonlocal open_diffs, allowed
        key = lambda e: e[:-1]
        sm = difflib.SequenceMatcher(None, nat, rec, autojunk=False)
        diffs = []                                  # (flip, what)
        for op, a0, a1, b0, b1 in sm.get_opcodes():
            if op == "equal":
                continue
            left = list(range(b0, b1))
            for a in range(a0, a1):                 # the same event at another flip, in order, inside this block
                b = next((b for b in left if key(rec[b]) == key(nat[a])), None)
                if b is None:
                    diffs.append((flip_of(nat[a]), "native only: %s" % show(nat[a])))
                else:
                    left.remove(b)
                    diffs.append((flip_of(rec[b]), "at another flip: native %s, baseline %s" % (show(nat[a]), show(rec[b]))))
            for b in left:
                diffs.append((flip_of(rec[b]), "baseline only: %s" % show(rec[b])))
        if not diffs:
            print("  %-4s %d events, equal" % (kind, len(rec)))
            return
        diffs.sort()
        ok = [(f, w, allow.flips("sound", kind, f)) for f, w in diffs]
        bad = [d for d in ok if not d[2]]
        print("  %-4s native %d, baseline %d events; %d differ (first at flip %d), %d allowed"
              % (kind, len(nat), len(rec), len(diffs), diffs[0][0], len(diffs) - len(bad)))
        for f, w, reason in (bad or ok)[:args.show]:
            print("       %s%s" % (w, "  [allowed: %s]" % reason if reason else ""))
        allowed += len(diffs) - len(bad)
        open_diffs += len(bad)
    print("%s against %s" % (Path(args.native).name, args.ref))
    compare("req", nr, rr, lambda e: e[4], lambda e: "code %s id %s pan %d prio %d flip %d" % e)
    if nb or not rb:
        compare("bgm", nb, rb, lambda e: e[1], lambda e: "%d flip %d" % e)
    else:
        print("  bgm  baseline %d starts; the native log has no bgm lines (not compared)" % len(rb))
    if args.pcm:
        nw, rw = rms_windows(args.pcm[0], args.window), rms_windows(args.pcm[1], args.window)
        silent = [i for i in range(min(len(nw), len(rw))) if rw[i] > args.silence and nw[i] <= args.silence]
        far = [i for i in range(min(len(nw), len(rw)))
               if i not in silent and rw[i] > args.silence and abs(nw[i] - rw[i]) > args.rms_tol * rw[i]]
        print("  rms  %d windows of %d flips (native %d); silent where the baseline is not: %d; RMS off by more "
              "than %.0f%%: %d" % (len(rw), args.window, len(nw), len(silent), args.rms_tol * 100, len(far)))
        for kind, bad in (("silent", silent), ("rms", far)):
            if bad:
                flip = bad[0] * args.window + 1
                reason = allow.flips("sound", "rms", flip)
                print("       %s first at flips %d-%d%s" % (kind, flip, flip + args.window - 1,
                                                          "  [allowed: %s]" % reason if reason else ""))
                if reason:
                    allowed += 1
                else:
                    open_diffs += 1
    return verdict(args, open_diffs, allowed)


def read_ppm(data):
    parts, at = [], 0
    while len(parts) < 4:                     # P6 W H MAX, whitespace and comments between
        while data[at:at + 1].isspace():
            at += 1
        if data[at:at + 1] == b"#":
            at = data.index(b"\n", at) + 1
            continue
        end = at
        while not data[end:end + 1].isspace():
            end += 1
        parts.append(data[at:end])
        at = end
    if parts[0] != b"P6" or parts[3] != b"255":
        raise ValueError("not an 8-bit P6 PPM")
    w, h = int(parts[1]), int(parts[2])
    return w, h, 3, data[at + 1:at + 1 + w * h * 3]


def read_png(data):
    """8-bit RGB/RGBA, non-interlaced (what the probe writes)."""
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError("not a PNG")
    at, idat, w = 8, b"", None
    while at < len(data):
        n, kind = struct.unpack(">I4s", data[at:at + 8])
        body = data[at + 8:at + 8 + n]
        if kind == b"IHDR":
            w, h, depth, ctype, _, _, inter = struct.unpack(">IIBBBBB", body)
            if depth != 8 or ctype not in (2, 6) or inter:
                raise ValueError("PNG kind %d/%d/%d not handled" % (depth, ctype, inter))
            ch = 3 if ctype == 2 else 4
        elif kind == b"IDAT":
            idat += body
        at += 12 + n
    raw, stride = zlib.decompress(idat), w * ch
    out, prev = bytearray(), bytearray(stride)
    for y in range(h):
        f, line = raw[y * (stride + 1)], bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        for i in range(stride):
            a = line[i - ch] if i >= ch else 0
            b, c = prev[i], prev[i - ch] if i >= ch else 0
            if f == 1:
                line[i] = (line[i] + a) & 255
            elif f == 2:
                line[i] = (line[i] + b) & 255
            elif f == 3:
                line[i] = (line[i] + ((a + b) >> 1)) & 255
            elif f == 4:
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                line[i] = (line[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        out += line
        prev = line
    return w, h, ch, bytes(out)


def read_image(path):
    data = Path(path).read_bytes()
    return read_png(data) if data[:4] == b"\x89PNG" else read_ppm(data)


def woven_diff(n, nc, r, rc, w, h, tol):
    """P154: pixels off between a native 448-line shot and a recomp PNG, which is two 224-line fields woven (the older
    one stale or interpolated). One field is compared: the best of the PNG's even or odd rows against the native even
    or odd lines (the recomp drew both fields at the same half-line offset). Returns (pixels, png rows, native lines)."""
    best = None
    for ref_row in (0, 1):
        for nat_row in (0, 1):
            bad = 0
            for y in range(0, h - 1, 2):
                i, j = (y + nat_row) * w * nc, (y + ref_row) * w * rc
                for x in range(w):
                    a, b = i + x * nc, j + x * rc
                    if max(abs(n[a] - r[b]), abs(n[a + 1] - r[b + 1]), abs(n[a + 2] - r[b + 2])) > tol:
                        bad += 1
            if best is None or bad < best[0]:
                best = (bad, ref_row, nat_row)
    return best


def frame(args):
    nw, nh, nc, n = read_image(args.native)
    rw, rh, rc, r = read_image(args.ref)
    allow = allow_of(args)
    name = args.name or Path(args.ref).stem.replace("frame_", "")
    if (nw, nh) != (rw, rh):
        print("%s: size native %dx%d, baseline %dx%d" % (name, nw, nh, rw, rh))
        return verdict(args, 1, 0)
    if getattr(args, "woven", False):
        bad, ref_row, nat_row = woven_diff(n, nc, r, rc, nw, nh, args.tol)
        reason = allow.frame(name, bad) if bad else None
        print("%s: %d of %d field pixels differ by more than %d (baseline rows %d, native lines %d)%s"
              % (name, bad, nw * (nh // 2), args.tol, ref_row, nat_row, "  [allowed: %s]" % reason if reason else ""))
        return verdict(args, 1 if bad and not reason else 0, 1 if reason else 0)
    bad = 0
    for p in range(nw * nh):
        i, j = p * nc, p * rc
        if max(abs(n[i] - r[j]), abs(n[i + 1] - r[j + 1]), abs(n[i + 2] - r[j + 2])) > args.tol:
            bad += 1
    reason = allow.frame(name, bad) if bad else None
    print("%s: %d of %d pixels differ by more than %d%s" % (name, bad, nw * nh, args.tol,
                                                            "  [allowed: %s]" % reason if reason else ""))
    return verdict(args, 1 if bad and not reason else 0, 1 if reason else 0)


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
    t.add_argument("ref")
    t.add_argument("--window", type=int, default=3)
    t.add_argument("--runs", type=int, default=8)
    t.set_defaults(fn=trace)
    r = sub.add_parser("ram")
    r.add_argument("native")
    r.add_argument("ref")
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
    so = sub.add_parser("sound", help="sdRequestN and BGM start sequences (PORT_SOUND_LOG / CVS2_SOUND_LOG lines)")
    so.add_argument("native")
    so.add_argument("ref", help="the baseline's sound.log")
    so.add_argument("--pcm", nargs=2, metavar=("NATIVE", "BASE"), help="raw 48 kHz stereo s16le captures")
    so.add_argument("--window", type=int, default=200, help="flips per RMS window")
    so.add_argument("--silence", type=float, default=16.0, help="RMS at or below this is silent")
    so.add_argument("--rms-tol", type=float, default=0.25)
    so.add_argument("--show", type=int, default=6, help="differing events listed")
    so.set_defaults(fn=sound)
    fr = sub.add_parser("frame", help="a native shot (PPM) against a baseline frame (PNG or PPM)")
    fr.add_argument("native")
    fr.add_argument("ref")
    fr.add_argument("--tol", type=int, default=8)
    fr.add_argument("--name", help="the frame's allow-list name (default: from the baseline file, frame_<flip>)")
    fr.add_argument("--woven", action="store_true",
                    help="the baseline is a recomp PNG (two woven fields): compare one field (P154)")
    fr.set_defaults(fn=frame)
    for p in (t, r, so, fr):
        p.add_argument("--allow", help="allow list (port/tools/parity_allow.txt)")
        p.add_argument("--entry", help="the baseline entry the allow rules are for (title, p68, modes/<mode>)")
        p.add_argument("--strict", action="store_true", help="exit 1 on a difference the allow list does not accept")
    args = ap.parse_args()
    if args.cmd == "ram" and bool(args.fixups) != bool(args.init):
        ap.error("--fixups and --init go together")
    sys.exit(args.fn(args) or 0)


if __name__ == "__main__":
    main()
