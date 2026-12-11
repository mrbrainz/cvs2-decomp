PSP-only update. The desktop version is still [v0.1](https://github.com/mrbrainz/cvs2-decomp/releases/tag/v0.1).

### What's new

- **Fixed a crash in fights with Nakoruru**, on any stage. It happened when the hawk flew back to its owner.
- **`cvs2_run.txt` is no longer written to the game folder**, and one left by v0.1 is deleted. To have a hang or power loss reported at the next start, add `run_txt=on` to `settings.txt`.

### Updating from v0.1

Build the game again with the new builder, then replace only `EBOOT.PBP` in `PSP/GAME/CVS2/` on your memory stick. Your settings and saves stay as they are.

### First time

**No game data is included.** You build the PSP game yourself from your own disc image of Capcom vs. SNK 2: Mark of the Millennium 2001 for PS2 (USA, SLUS-20246). The result is a normal, self-contained PSP game: one `EBOOT.PBP`, and the disc image isn't needed on the PSP.

1. Download the package for your computer (below).
2. Open the **CvS2 EBOOT Builder** and choose your disc image. It can be an `.iso`, `.bin`/`.cue`, `.cso`, `.zso`, or a `.zip` of one of these.
3. Copy the `CVS2` folder it makes into `PSP/GAME/` on your memory stick.
4. Play it from Game > Memory Stick (or open `CVS2/EBOOT.PBP` in PPSSPP).

Don't share the built EBOOT: it contains game data from your disc.

### Downloads

| Your computer | Package |
|---|---|
| Windows | `cvs2-psp-v0.1.1-windows.zip` |
| macOS (Apple silicon and Intel) | `cvs2-psp-v0.1.1-macos.zip` |
| Linux x64 / arm64 | `cvs2-psp-v0.1.1-linux-x64.tar.gz` / `cvs2-psp-v0.1.1-linux-arm64.tar.gz` |
| Anything with Python 3 | `cvs2-psp-v0.1.1-pypack.zip` |

The builders aren't signed, so Windows and macOS warn the first time you open them. The README in each package explains how to open them anyway.

### What you need

- A PSP-2000 or later with custom firmware, or PPSSPP. The PSP-1000 doesn't have enough memory.
- About 220 MB free on the memory stick.
