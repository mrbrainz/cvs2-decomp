#!/usr/bin/env python3
"""Dump per-character animation frames with hurtboxes and attack boxes.

Reads the character's files straight from the AFS archives (see tools/afs.py) using the
tables in the ELF: pl_tbl_tbl (animation file) and pl_hit_tbl (hitbox file), 48 entries
each. Layouts (evidence in NOTES.md "Character data files"):
  anim file: u32[0] -> u32 kind_off[]; kind_off[k] -> u32 frame_off[no]; frames are 20-byte
             PL_FRAME records at base + frame_off (pl_char_set 0x1A31F0, pl_char_move 0x1A3110)
  hit file:  u32[1] -> 8-byte hurt sets; u32[2] -> u32[5] tables: head, body, foot boxes
             (HITBOX), table 3 (unknown, PLW+0x16C), ATKBOX[] (32 bytes) (pl_type_set 0x272A10)
Output is derived from the disc: write it under assets/ (gitignored), never commit it.

Usage: framedata.py [dump] <char 0..47 | code e.g. RYU> [kind|proj|eff]
       framedata.py kyo-paths FIRST|- SECOND|-  (explicit accepted-input frames; JSON stdout)
       framedata.py all [outdir]   (default assets/fd: writes <outdir>/<ch>.txt for 0..47)
       framedata.py export --json [out]   (default try/framedata.json: all characters, every
             animation with a frame summary; same numbers as the "  = " lines of `all`)
       framedata.py unlabelled [export.json]   (D67: why each kind-2 animation has no label)
Layers (D55): fd_disc (ELF/AFS reads, tables), fd_labels (names, inputs, meter; label cache),
fd_timing (frame_numbers, handler sims, CODE_DRIVEN), fd_export (dump, export_json). This file is
the CLI and re-exports every layer's names, so `import framedata` and runpy scripts keep working.
Move labels (charset_calls over asm/) are cached in build/framedata_labels.pkl, rebuilt when
tools/framedata.py, tools/fd_disc.py, tools/fd_labels.py,
tools/charset_calls.py, config/symbol_addrs.txt, the ELF or asm/ change."""
import argparse, collections, contextlib, json, os, sys
sys.path.insert(0, "tools")
import fd_disc, fd_labels, fd_timing, fd_export

# One namespace for importers (em_dump.py, tests, scratch scripts via runpy): the same objects as
# the layers, so the shared dicts (CODE_DRIVEN, INPUTS, ...) are filled in one place.
for _m in (fd_disc, fd_labels, fd_timing, fd_export):
    globals().update({k: v for k, v in vars(_m).items() if not k.startswith("__")})
del _m

COMMANDS = ("dump", "all", "export", "kyo-paths", "unlabelled")


def char_id(s):
    """0..47 or a roster code (case-insensitive) -> character id."""
    codes = [c for c, _ in fd_disc.NAMES]
    if s.isdigit() and int(s) < len(codes):
        return int(s)
    if s.upper() in codes:
        return codes.index(s.upper())
    raise argparse.ArgumentTypeError(f"unknown character {s!r}: 0..{len(codes) - 1} or one of {' '.join(codes)}")


def frame_arg(s):
    return None if s == "-" else int(s)


def parser():
    ap = argparse.ArgumentParser(prog="framedata.py", description=__doc__.split("\n")[0],
                                 epilog="A first argument that is not a command is a character (dump).")
    sub = ap.add_subparsers(dest="cmd", required=True)
    d = sub.add_parser("dump", help="one character's animations, boxes and frame summaries")
    d.add_argument("char", type=char_id, help="0..47 or a code such as RYU")
    d.add_argument("only", nargs="?", help="kind number, proj or eff")
    a = sub.add_parser("all", help="write <outdir>/<ch>.txt for every character")
    a.add_argument("outdir", nargs="?", default="assets/fd")
    e = sub.add_parser("export", help="all characters to one JSON file")
    e.add_argument("--json", action="store_true", help="JSON output (the only format)")
    e.add_argument("out", nargs="?", default="try/framedata.json")
    e.add_argument("--harness", metavar="MEASURED", help="framedata_measure.py result: chained moves take their "
                   "measured hit/block timing (D75, fd_harness_timing)")
    u = sub.add_parser("unlabelled", help="why each unlabelled kind-2 animation has no label (D67)")
    u.add_argument("export", nargs="?", help="an export JSON (default: build one)")
    k = sub.add_parser("kyo-paths", help="Kyo 2/0xF with explicit accepted-input frames (JSON stdout)")
    k.add_argument("first", type=frame_arg, help="frame number or -")
    k.add_argument("second", type=frame_arg, help="frame number or -")
    return ap


def parse(argv):
    argv = list(argv)
    if argv and argv[0].lower() in COMMANDS:
        argv[0] = argv[0].lower()
    elif argv and not argv[0].startswith("-"):
        argv.insert(0, "dump")
    return parser().parse_args(argv)


def main(argv=None):
    args = parse(sys.argv[1:] if argv is None else argv)
    if args.cmd == "kyo-paths":
        print(json.dumps(fd_timing.kyo_path(args.first, args.second), indent=2))
        return
    fd_timing.CODE_DRIVEN.update(fd_timing._code_driven())  # not needed for kyo-paths
    if args.cmd == "export" and args.harness:
        import fd_harness_timing, framedata_measure
        doc = fd_export.export_doc()
        n = fd_harness_timing.apply(doc, json.load(open(args.harness)), framedata_measure.adv_candidates)
        import hashlib, subprocess
        git = subprocess.run(["git", "rev-parse", "HEAD"], capture_output=True, text=True).stdout.strip() or None
        doc["meta"]["harness"] = {"file": args.harness, "moves": n, "source": fd_harness_timing.SOURCE,
                                  "sha256": hashlib.sha256(open(args.harness, "rb").read()).hexdigest()}
        doc["meta"]["build"] = {"git": git}
        doc["meta"]["notes"].append(
            "timing_source harness (D75/D78): the game plays more than the move's own records (harness.why per side: "
            "chain = other animations, harness.handlers the functions that pl_char_set each one; own animation = step "
            "handlers hold or cut records; harness.steps the step-table functions run, original asm); "
            "startup/active/recovery/total and the advantages of the sides in harness.sides come from the native "
            "harness against Kyo at harness.<side>.gap, the disc numbers stay under disc; top-level timing is the "
            "first listed side's. adv_hit_harness / adv_block_harness: timing equal but the harness advantage is "
            "none the export's definition gives (later hits juggling, a later frame connecting at the harness gap)")
        fd_export._write(args.out, doc)
        print(f"{args.out}: {sum(len(c['moves']) for c in doc['characters'])} moves, {n} with harness timing")
    elif args.cmd == "export":
        fd_export.export_json(args.out)
    elif args.cmd == "unlabelled":
        doc = json.load(open(args.export)) if args.export else fd_export.export_doc()
        rows = fd_export.unlabelled_report(doc)
        for name, n, why in rows:
            print(f"{name}\t2/{n}\t{why}")
        kinds = collections.Counter(why.split(" ")[0] for _, _, why in rows)
        print(f"{len(rows)} unlabelled kind-2 animations: " + ", ".join(f"{k} {v}" for k, v in sorted(kinds.items())))
    elif args.cmd == "all":
        os.makedirs(args.outdir, exist_ok=True)
        for ch in range(len(fd_disc.NAMES)):
            with open(f"{args.outdir}/{ch}.txt", "w") as f, contextlib.redirect_stdout(f):
                fd_export.dump(ch, None)
    else:
        only = args.only
        fd_export.dump(args.char, int(only) if only and only.isdigit() else only)


if __name__ == "__main__":
    main()
