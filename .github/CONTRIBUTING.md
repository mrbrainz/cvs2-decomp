# Contributing

This is a study decompilation of Capcom vs. SNK 2 (PS2, NTSC-U, SLUS-20246). All game code is C that builds to the
same bytes as the original. The work now is making it readable, documenting it, and the native port.

`CONTEXT.md` is the rule book for AI agents. People only need this page.

## The one rule that cannot bend

**Never commit anything that comes from the disc.** That means the disc image, the game executable, extracted files,
disassembly (`.s`), object files, dumps and screenshots of game assets. You build from your own copy of the game.
Those files live in ignored folders (`disc/`, `asm/`, `assets/`, `build/`). Add files by name; never use `git add -A`
or `git add .`.

## Build it

You need your own NTSC-U disc image, about 1 GB free, and macOS or Linux on x86-64. Apple silicon needs Rosetta
(`softwareupdate --install-rosetta`). The steps were checked on an Apple silicon Mac; the Linux ones are UNVERIFIED.
Run everything from the repo root.

1. **Clone, with the one submodule the build needs, and turn on the commit check:**

   ```sh
   git clone https://github.com/mrbrainz/cvs2-decomp.git
   cd cvs2-decomp
   git submodule update --init tools/mwccgap
   git config core.hooksPath .githooks
   ```

2. **Install the build tools:** ninja and the MIPS binutils, and Python 3.9 or newer.

   ```sh
   brew install ninja mipsel-linux-gnu-binutils                      # macOS
   sudo apt install ninja-build binutils-mipsel-linux-gnu python3-venv libarchive-tools   # Debian, Ubuntu
   ```

3. **Install the Python packages:**

   ```sh
   python3 -m venv .venv
   .venv/bin/pip install -r requirements.txt
   ```

4. **Get the compiler.** It is Metrowerks' PS2 compiler 2.4.1.01, which we do not distribute. The decomp community
   calls the package `mwcps2-2.4-001213` ([decompme/compilers](https://github.com/decompme/compilers/releases)).
   Unpack it so that these files exist:

   ```
   tools/compilers/mwcps2-2.4-001213/mwccps2.exe
   tools/compilers/mwcps2-2.4-001213/LMGR326B.DLL
   ```

   SHA-256 of `mwccps2.exe`: `98d3fb6fc362c6b28208e1cc05ff25e32b7c78ffca0c3114cde5392a67c06294`.

5. **Get wibo**, which runs that Windows compiler. Use [release 1.2.0](https://github.com/decompals/wibo/releases/tag/1.2.0):
   `wibo-macos` on a Mac, `wibo-x86_64` on Linux. Keep the file name, put it in `tools/bin/`, and make it executable:

   ```sh
   chmod +x tools/bin/wibo-*
   tools/mwcc.sh -version </dev/null      # prints: Version 2.4 (Engineering Build 0017)
   ```

6. **Extract your disc** into `disc/` and check the executable:

   ```sh
   mkdir -p disc
   bsdtar -xf "/path/to/your.iso" -C disc
   shasum disc/SLUS_202.46      # 037d8b486b5cdeccae12299ced6a89292cffc0c3
   ```

   Another hash means another version of the game. It will not work.

7. **Split and build:**

   ```sh
   .venv/bin/python configure.py      # splits the executable into asm/ and writes build.ninja
   ninja                              # ends with: OK: byte-identical
   ```

   `OK: byte-identical` is the whole test: the file you built equals the one on your disc.

If something fails:

- `MISMATCH`: your change altered the code. With no change of yours, run `.venv/bin/python configure.py --split`,
  then `ninja`.
- You added or removed a `src/*.c` file, or edited `config/`: run `.venv/bin/python configure.py --split` again.
- The compiler hangs when you run it by hand: add `</dev/null`.

To build the native game instead, see `python3 tools/build_game.py --help`. That needs no compiler from step 4.

## Pick something to do

Work is kept as tickets. With [Node.js](https://nodejs.org) installed:

```sh
node tools/backlog.mjs list            # open tickets; add port, research, matching or tech-debt
node tools/backlog.mjs show D47        # one ticket in full
```

You can also open `docs/backlogs.html` in a browser. Choose a ticket that is `Ready` and whose `depends` are done.

**Claim it** by opening a GitHub issue titled with the ticket ID, such as "D47: ...". First check that no open issue
has that ID, and that the ticket's `row` is `free` in the Ownership table in `CONTEXT.md`. You do not need to edit
`CONTEXT.md` or the ticket files; the maintainer does that. Small fixes need no ticket.

## Changing game code

Every change in `src/` must keep the build byte-identical. Work on one file at a time and run `ninja` after each
kind of change.

- **Safe:** renaming locals and parameters, `#define`s and `enum`s for constants, comments.
- **Usually safe, so check:** `void *` to `PLW *`, full prototypes, `M2C_FIELD(...)` to a named struct member.
- **Keep struct copies** such as `*(V3f *)&wk->pos_fx_x = ...`. Field-by-field copies compile differently.
- **Keep signedness and width.** `s8` and `u8` use different load instructions.
- **Keep `*_bits` members** where the code stores a float's bit pattern as an integer.
- **No tricks:** no dead code, inline asm or invented arguments just to get a match.
- **Do not guess names.** A name needs evidence. Otherwise leave `unk_XXX`, or mark it `maybe_` or `UNVERIFIED`.
- `include/plw.h` is generated. Its source is `include/fields/PLW.txt`; ask in your issue before changing it.
- `port/tools/wasm_fix.py` patches some `src/` lines by exact text. Search it for your file name before you edit.

The measurements behind these rules are in [docs/matching/readability.md](../docs/matching/readability.md). Compiler
background is in [NOTES.md](../NOTES.md).

## Send a change

1. Fork the repo and make a branch.
2. Run the checks for what you touched:
   - `src/`, `include/` or `config/`: `ninja` ends with `OK: byte-identical`.
   - a tool: its test, `python3 tools/test_NAME.py`.
   - `port/`: the matching `make -C port` test (`port/README.md`).
   - docs: every claim about the game gives an address; guesses say UNVERIFIED.
3. Commit small steps. The commit check refuses files that look disc-derived, files over 512 KB and new files in the
   repo root. If it stops you, unstage the file; do not skip the check. With Node.js installed it may also refresh the
   progress block in `README.md`, which is fine.
4. Open a pull request. Name the ticket and paste the last line of `ninja`. No automatic check can do this for you,
   because the build needs the disc.

The project's own work (tools, docs, headers, port host code) is MIT, and so is what you add to it. Nobody is granted
rights to the reconstructed game C in `src/`. See [LICENSE](../LICENSE).
