#!/usr/bin/env python3
"""Import the hitbox viewer's graphics and data from your own disc image (D60).

One command for a fresh checkout:
    python3 tools/viewer_import.py --iso "PATH/your disc.iso"

Steps (each skipped when its output is already there; --force redoes them):
  1. disc/   ISO9660 files extracted from the image (pure Python, 2048-byte sectors), the same tree as
             README "Setup" step 1 (`7z x -odisc <iso>`); disc/SLUS_202.46 must match the sha1 in config/cvs2.yaml.
             Without --iso an existing disc/ is used.
  2. .venv   splat64 for the move labels (tools/charset_calls.full_asm). Missing: run README "Setup"
             step 3, or pass --venv to have this script run it (python3 -m venv .venv + pip install -r requirements.txt).
  3. assets/ss/<set>/   the 48 character sprite sets (tools/ss.py dump: frames/, chars/, frames.txt).
  4. assets/fd/viewer.json   tools/framedata.py viewer (export + sprite origins).
Then open the dashboard app and click "Hitbox viewer". Everything written is disc-derived and gitignored
(disc/, assets/, build/, try/): nothing here is ever committed."""
import argparse, concurrent.futures, hashlib, os, re, struct, subprocess, sys
import functools
print = functools.partial(print, flush=True)  # keep step lines in order with the child processes' output

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SECTOR = 2048
SETS = [349 + 3 * ch for ch in range(48)]  # pl_pak_tbl 0x3CC150: 349 + 3 x chr_id (docs/assets.md)


class IsoError(ValueError):
    pass


def iso_files(f):
    """(path, lba, size) for every file of an ISO9660 image (primary volume descriptor at sector 16)."""
    f.seek(16 * SECTOR)
    pvd = f.read(SECTOR)
    if pvd[1:6] != b"CD001" or pvd[0] != 1:
        raise IsoError("no ISO9660 primary volume descriptor at sector 16 (raw .bin/.img? convert it to a 2048-byte-sector .iso)")
    root = pvd[156:156 + 34]
    todo, seen = [("", *struct.unpack_from("<I", root, 2), *struct.unpack_from("<I", root, 10))], set()
    while todo:
        path, lba, size = todo.pop()
        if lba in seen:
            raise IsoError(f"directory loop at sector {lba}")
        seen.add(lba)
        f.seek(lba * SECTOR)
        data = f.read(size)
        o = 0
        while o < len(data):
            n = data[o]
            if n == 0:  # records never cross a sector: skip to the next one
                o = (o // SECTOR + 1) * SECTOR
                continue
            rec = data[o:o + n]
            o += n
            name_len = rec[32]
            raw = rec[33:33 + name_len]
            if raw in (b"\0", b"\1"):
                continue
            name = raw.decode("ascii").split(";")[0].rstrip(".")
            if not re.fullmatch(r"[A-Za-z0-9_.\-]+", name):
                raise IsoError(f"unexpected file name {raw!r} in {path or '/'}")
            elba, esize = struct.unpack_from("<I", rec, 2)[0], struct.unpack_from("<I", rec, 10)[0]
            if rec[25] & 0x80:
                raise IsoError(f"{path}/{name}: multi-extent files are not supported")
            if rec[25] & 2:
                todo.append((f"{path}/{name}", elba, esize))
            else:
                yield f"{path}/{name}".lstrip("/"), elba, esize


def extract_iso(iso, out, force=False, log=print):
    """Copy every file of the image to out/ (same size already there = kept unless force)."""
    n = 0
    with open(iso, "rb") as f:
        for path, lba, size in sorted(iso_files(f)):
            dst = os.path.join(out, path)
            if not force and os.path.exists(dst) and os.path.getsize(dst) == size:
                continue
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            f.seek(lba * SECTOR)
            tmp = dst + ".part"
            with open(tmp, "wb") as w:
                left = size
                while left:
                    b = f.read(min(left, 1 << 22))
                    if not b:
                        raise IsoError(f"{path}: image ends before the file does")
                    w.write(b)
                    left -= len(b)
            os.replace(tmp, dst)
            n += 1
            log(f"  disc/{path} ({size:,} bytes)")
    return n


def elf_sha1_ok(root):
    want = re.search(r"^sha1:\s*([0-9a-f]{40})", open(os.path.join(root, "config/cvs2.yaml")).read(), re.M).group(1)
    have = hashlib.sha1(open(os.path.join(root, "disc/SLUS_202.46"), "rb").read()).hexdigest()
    return have == want, have, want


def venv_ok(root):
    import glob
    return any(os.path.isdir(os.path.join(p, "splat")) for p in glob.glob(os.path.join(root, ".venv/lib/python3*/site-packages")))


def _dump_set(args):
    root, s = args
    os.chdir(root)
    sys.path.insert(0, os.path.join(root, "tools"))
    import ss
    ss.dump(str(s), f"assets/ss/{s}")
    return s


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0], epilog="Details: docs/chardata.md \"Hitbox viewer (D60)\".")
    ap.add_argument("--iso", help="your disc image (.iso); omit to use an existing disc/")
    ap.add_argument("--venv", action="store_true", help="create .venv and install requirements.txt if splat is missing")
    ap.add_argument("--force", action="store_true", help="re-extract and re-dump even when outputs exist")
    ap.add_argument("--jobs", type=int, default=min(8, os.cpu_count() or 1), help="parallel sprite-set dumps")
    a = ap.parse_args(argv)
    os.chdir(ROOT)

    print("1/4 disc files")
    if a.iso:
        n = extract_iso(a.iso, "disc", a.force)
        print(f"  {n} file(s) written to disc/" if n else "  disc/ already matches the image")
    if not os.path.exists("disc/SLUS_202.46") or not os.path.exists("disc/PS2/AFS02.AFS"):
        sys.exit("disc/ is missing the game files: pass --iso \"PATH/your disc.iso\"")
    ok, have, want = elf_sha1_ok(ROOT)
    if not ok:
        sys.exit(f"disc/SLUS_202.46 sha1 {have} != {want} (config/cvs2.yaml): not the SLUS-20246 disc this project targets")
    print("  disc/SLUS_202.46 sha1 OK")

    print("2/4 .venv (splat, for move labels)")
    if not venv_ok(ROOT):
        if not a.venv:
            sys.exit("no .venv with splat: run\n  python3 -m venv .venv && .venv/bin/pip install -r requirements.txt\n"
                     "or rerun with --venv")
        subprocess.run([sys.executable, "-m", "venv", ".venv"], check=True)
        subprocess.run([".venv/bin/pip", "install", "-r", "requirements.txt"], check=True)
    print("  OK")

    print("3/4 sprite sets -> assets/ss/")
    todo = [s for s in SETS if a.force or not os.path.exists(f"assets/ss/{s}/frames.txt")]
    if todo:
        with concurrent.futures.ProcessPoolExecutor(max(1, a.jobs)) as ex:
            for s in ex.map(_dump_set, [(ROOT, s) for s in todo]):
                pass
    print(f"  {len(todo)} dumped, {len(SETS) - len(todo)} already there")

    print("4/4 viewer data -> assets/fd/viewer.json")
    subprocess.run([sys.executable, "tools/framedata.py", "viewer"], check=True, stdin=subprocess.DEVNULL)
    print("Done: open the dashboard app (Matching Dashboard.command) and click \"Hitbox viewer\" (/hitbox/).")


if __name__ == "__main__":
    main()
