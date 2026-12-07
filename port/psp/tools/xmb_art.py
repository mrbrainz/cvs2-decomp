#!/usr/bin/env python3
"""XMB art from the user's CvS2 USA (SLUS-20246) disc image:
ICON0.PNG (144x80) and PIC1.PNG (480x272).

Usage:
  xmb_art.py ISO OUTDIR      writes OUTDIR/ICON0.PNG, PIC1.PNG, psp_icon0.h

Source asset details (for P182 Go builder parity):
  Archive: /PS2/AFS02.AFS, entry 266
    AFS02 directory entry at byte offset 8 + 8 * 266 = 2136 (0x858):
      offset = 0x01a56000, compressed size = 107092 bytes.
    Decompress with Meltw (tools/melt.py) -> 200512 bytes texture archive.
    16-byte records at decompressed offset 0:
      - offset 0x00040: 256x256 PSMT8 TIM2 (Ryu + "CAPCOM", left half)
      - offset 0x10540: 256x256 PSMT8 TIM2 (Kyo + "VS. SNK 2", right half)
      - offset 0x20a40: 256x256 PSMT8 TIM2 (bottom half y=128..255: CvS2 logo)

  ICON0.PNG (144x80):
    TIM2 at 0x20a40 (256x256) -> crop (x=20, y=128, w=228, h=128)
    -> premultiplied-alpha triangle resize to 144x80.
  PIC1.PNG (480x272):
    Stitch TIM2 at 0x40 (left) + TIM2 at 0x10540 (right) -> 512x256
    -> premultiplied-alpha triangle resize to 544x272
    -> center-crop (x=32, y=0, w=480, h=272).
"""
import os
import struct
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import melt
import tex

sys.path.insert(0, os.path.join(ROOT, "port", "psp", "pack"))
import psp_pack

AFS02_ART_ENTRY = 266
TIM2_OFF_LEFT = 0x00040
TIM2_OFF_RIGHT = 0x10540
TIM2_OFF_LOGO = 0x20A40


class Img:
    """Premultiplied-alpha float RGBA image for crisp bilinear resampling."""

    def __init__(self, w: int, h: int, px=None):
        self.w = w
        self.h = h
        self.px = px if px is not None else [[0.0] * 4 for _ in range(w * h)]

    @classmethod
    def from_rgba(cls, w: int, h: int, rgba: bytes) -> "Img":
        px = []
        for i in range(0, len(rgba), 4):
            a = rgba[i + 3] / 255.0
            px.append([rgba[i] * a, rgba[i + 1] * a, rgba[i + 2] * a, a * 255.0])
        return cls(w, h, px)

    def crop(self, x: int, y: int, w: int, h: int) -> "Img":
        return Img(
            w,
            h,
            [list(self.px[(y + j) * self.w + x + i]) for j in range(h) for i in range(w)],
        )

    def hstack(self, right: "Img") -> "Img":
        if self.h != right.h:
            raise ValueError("height mismatch")
        px = []
        for y in range(self.h):
            px.extend(list(p) for p in self.px[y * self.w : (y + 1) * self.w])
            px.extend(list(p) for p in right.px[y * right.w : (y + 1) * right.w])
        return Img(self.w + right.w, self.h, px)

    def resize(self, w: int, h: int) -> "Img":
        return self._axis(w, True)._axis(h, False)

    def _axis(self, n: int, horiz: bool) -> "Img":
        """Triangle filter, widened when shrinking (PIL BILINEAR style)."""
        src = self.w if horiz else self.h
        scale = src / n
        sup = max(scale, 1.0)
        taps = []
        for o in range(n):
            c = (o + 0.5) * scale
            lo, hi = max(0, int(c - sup)), min(src, int(c + sup) + 1)
            ws = [(k, max(0.0, 1.0 - abs((k + 0.5 - c) / sup))) for k in range(lo, hi)]
            t = sum(wt for _, wt in ws) or 1.0
            taps.append([(k, wt / t) for k, wt in ws if wt])
        ow, oh = (n, self.h) if horiz else (self.w, n)
        out = Img(ow, oh)
        for y in range(oh):
            for x in range(ow):
                acc = out.px[y * ow + x]
                for k, wt in taps[x if horiz else y]:
                    s = self.px[y * self.w + k] if horiz else self.px[k * self.w + x]
                    for c in range(4):
                        acc[c] += s[c] * wt
        return out

    def rgba(self) -> bytes:
        out = bytearray()
        for r, g, b, a in self.px:
            f = 255.0 / a if a > 0 else 0.0
            out += bytes(min(255, max(0, round(v))) for v in (r * f, g * f, b * f, a))
        return bytes(out)


def _tim2_img(archive: bytes, offset: int) -> Img:
    w, h, rgba, _ = next(tex.tim2_pictures(archive[offset:]))
    return Img.from_rgba(w, h, rgba)


def render_xmb_art(archive: bytes) -> tuple[Img, Img]:
    """Compose (ICON0 144x80, PIC1 480x272) from decompressed AFS02[266] bytes."""
    logo = _tim2_img(archive, TIM2_OFF_LOGO)
    icon = logo.crop(20, 128, 228, 128).resize(144, 80)

    left = _tim2_img(archive, TIM2_OFF_LEFT)
    right = _tim2_img(archive, TIM2_OFF_RIGHT)
    pic1 = left.hstack(right).resize(544, 272).crop(32, 0, 480, 272)
    return icon, pic1


def extract_xmb_art(iso_path: str, outdir: str) -> tuple[str, str]:
    """Extract ICON0.PNG, PIC1.PNG, and psp_icon0.h from iso_path into outdir."""
    os.makedirs(outdir, exist_ok=True)
    with psp_pack.open_image(iso_path) as iso:
        files = psp_pack.iso_files(iso)
        if "/PS2/AFS02.AFS" not in files:
            raise FileNotFoundError(f"{iso_path}: missing /PS2/AFS02.AFS")
        base = files["/PS2/AFS02.AFS"][0] * psp_pack.SECTOR
        iso.seek(base + 8 + 8 * AFS02_ART_ENTRY)
        off, size = struct.unpack("<II", iso.read(8))
        iso.seek(base + off)
        compressed = iso.read(size)

    archive = melt.melt(compressed, limit=max(8 << 20, 16 * len(compressed)))
    icon, pic1 = render_xmb_art(archive)

    icon0_path = os.path.join(outdir, "ICON0.PNG")
    pic1_path = os.path.join(outdir, "PIC1.PNG")
    tex.write_png(icon0_path, 144, 80, icon.rgba())
    tex.write_png(pic1_path, 480, 272, pic1.rgba())

    with open(icon0_path, "rb") as f:
        data = f.read()
    with open(os.path.join(outdir, "psp_icon0.h"), "w", encoding="utf-8") as f:
        f.write(
            "/* generated by port/psp/tools/xmb_art.py */\n"
            f"static const unsigned char psp_icon0[{len(data)}] = {{"
            + ",".join(str(b) for b in data)
            + "};\n"
        )
    return icon0_path, pic1_path


def main(argv: list[str] | None = None) -> int:
    args = sys.argv[1:] if argv is None else argv
    if len(args) != 2:
        sys.stderr.write("usage: xmb_art.py ISO OUTDIR\n")
        return 2
    extract_xmb_art(args[0], args[1])
    print(f"ICON0 144x80, PIC1 480x272 -> {args[1]}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
