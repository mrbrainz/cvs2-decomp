PSP-only update. The desktop version is still [v0.1](https://github.com/mrbrainz/cvs2-decomp/releases/tag/v0.1).

### What's new

- **The PSP-1000 is supported.** Arcade and 3-on-3 fights fit in its smaller memory, with sleep and autosave working. On a PSP-2000 or later nothing changes in how memory is used.
- **Widescreen (16:9), on by default.** You see more of each stage, and the fight HUD spreads to the screen edges with the health bars running into the timer. Story scenes made for 4:3 stay 4:3. To get the old picture back, set `widescreen=off` in `settings.txt`; `L+R+Select` switches between widescreen and 4:3 during play.
- **Analog nub as a second d-pad.** It moves like the d-pad, in eight directions. It is on by default on the PSP-1000; set `nub=on` or `nub=off` in `settings.txt` to choose on any model.
- **`dpad_fix=on`** in `settings.txt` helps a worn d-pad that skips its down diagonals (off by default).
- **Fixed:** the windmill stage's sky could be hidden behind its backdrop.

### Updating from v0.1 or v0.1.1

Build the game again with the new builder, then replace only `EBOOT.PBP` in `PSP/GAME/CVS2/` on your memory stick. Your settings and saves stay as they are. An older `settings.txt` without a `widescreen` line gets widescreen.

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
| Windows | `cvs2-psp-v0.2.0-windows.zip` |
| macOS (Apple silicon and Intel) | `cvs2-psp-v0.2.0-macos.zip` |
| Linux x64 / arm64 | `cvs2-psp-v0.2.0-linux-x64.tar.gz` / `cvs2-psp-v0.2.0-linux-arm64.tar.gz` |
| Anything with Python 3 | `cvs2-psp-v0.2.0-pypack.zip` |

The builders aren't signed, so Windows and macOS warn the first time you open them. The README in each package explains how to open them anyway.

### What you need

- Any PSP with custom firmware (PSP-1000 included), or PPSSPP.
- About 220 MB free on the memory stick.
