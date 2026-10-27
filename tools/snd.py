#!/usr/bin/env python3
"""Sound data for CvS2 (PS2): Tamsoft sound packs (AFS01) and ADX streams (AFS00) -> WAV.

Sound pack = AFS01 entry n (game file 0x10000 + n), loaded by sdInitN / sd*VoiceLoadN
(LoadBin + tmsndPackLoad(buf, slot)); the IOP driver gets the whole pack. Layout:
  u32 (offset, size) x 4, zero padded to 0x40:
    [0] HD  - Sony "IECS" sound bank header (Vers/Head/Vagi/Smpl/Sset/Prog chunks)
    [1] BD  - PS-ADPCM (VAG) sample body, offsets from Vagi
    [2] Tamsoft "TSDRTseq" table ("RDSTqesT" on disc: magic, u32 size, then u32 per id:
        low 24 bits = offset into this part, high byte = flags)
    [3] request table, 16-byte records (u8 kind, ...; see NOTES)
Vagi chunk (in HD): "IECSigaV", u32 size, u32 max_index, u32 offset[max_index + 1]
(relative to the chunk); entry = u32 bd_offset, u16 sample_rate, u8 loop, u8 pad.

Usage: snd.py list                      packs with sample counts
       snd.py pack <n> <outdir>         every VAG of AFS01 entry n -> WAV
       snd.py packs <outdir>            all packs
       snd.py adx <n> <outdir>          AFS00 entry n (ADX stream) -> WAV
       snd.py adxs <outdir>             all of AFS00"""
import math, os, struct, sys, wave
sys.path.insert(0, os.path.dirname(__file__))
import afs

VAG_COEF = [(0, 0), (60, 0), (115, -52), (98, -55), (122, -60)]

def _require(condition, message):
    """Keep safety/format checks active under python -O."""
    if not condition:
        raise ValueError(message)


def decode_vag(bd, off, end=None):
    """PS-ADPCM: 16-byte frames (shift|filter<<4, flags, 14 data bytes = 28 samples).
    Stops at the flag-1 (end) frame or at `end`."""
    out = []
    h1 = h2 = 0
    end = end or len(bd)
    p = off
    while p + 16 <= end:
        sf, flags = bd[p], bd[p + 1]
        shift, filt = sf & 15, min(sf >> 4, 4)
        c1, c2 = VAG_COEF[filt]
        if flags == 7:  # unused / padding frame
            break
        for b in bd[p + 2:p + 16]:
            for nib in (b & 15, b >> 4):
                s = (nib - 16 if nib & 8 else nib) << 12
                s = (s >> shift) + ((h1 * c1 + h2 * c2 + 32) >> 6)
                s = max(-32768, min(32767, s))
                out.append(s)
                h2, h1 = h1, s
        p += 16
        if flags & 1:
            break
    return out

def write_wav(path, rate, samples, channels=1):
    with wave.open(path, "wb") as w:
        w.setnchannels(channels); w.setsampwidth(2); w.setframerate(rate)
        w.writeframes(struct.pack(f"<{len(samples)}h", *samples))

def pack_parts(d):
    return [struct.unpack_from("<II", d, 8 * i) for i in range(4)]

def hd_vags(hd):
    """[(bd_offset, rate, loop)] from the HD Vagi chunk."""
    head = hd.find(b"IECSdaeH")
    vagi_off, = struct.unpack_from("<I", hd, head + 0x20)
    _require(hd[vagi_off:vagi_off + 8] == b"IECSigaV", hd[vagi_off:vagi_off + 8])
    n, = struct.unpack_from("<I", hd, vagi_off + 12)
    offs = struct.unpack_from(f"<{n + 1}I", hd, vagi_off + 16)
    return [struct.unpack_from("<IHB", hd, vagi_off + o) for o in offs]

def pack_samples(e):
    d = afs.entry(0x10000 | e)
    (ho, hs), (bo, bs), _, _ = pack_parts(d)
    hd, bd = d[ho:ho + hs], d[bo:bo + bs]
    vags = hd_vags(hd)
    starts = sorted(set(v[0] for v in vags)) + [len(bd)]
    for i, (off, rate, loop) in enumerate(vags):
        end = starts[starts.index(off) + 1]
        yield i, rate, loop, decode_vag(bd, off, end)

def raw_entry(n, e, disc="disc/PS2"):
    """Entry e of AFS0n by archive number (afs.entry maps archive 0 to AFS02)."""
    with open(f"{disc}/AFS{n:02d}.AFS", "rb") as f:
        f.seek(8 + 8 * e)
        off, size = struct.unpack("<II", f.read(8))
        f.seek(off)
        return f.read(size)

# ---------------------------------------------------------------- ADX (CRI, AFS00)
def decode_adx(d):
    _require(d[0] == 0x80, 'validation failed')
    off, enc, bsize, bits, ch, rate, total, hp = struct.unpack_from(">HBBBBIIH", d, 2)
    _require(enc == 3 and bsize == 18 and bits == 4, (enc, bsize, bits))
    a = math.sqrt(2) - math.cos(2 * math.pi * hp / rate)
    b = math.sqrt(2) - 1
    c = (a - math.sqrt((a + b) * (a - b))) / b
    c1, c2 = int(c * 8192), int(c * c * -4096)
    hist = [[0, 0] for _ in range(ch)]
    out = [0] * (total * ch)
    p, n = off + 4, 0
    while n < total and p + 18 * ch <= len(d):
        for k in range(ch):
            scale = (struct.unpack_from(">H", d, p)[0] & 0x1FFF) + 1
            h = hist[k]
            for i in range(32):
                nib = d[p + 2 + i // 2]
                nib = nib >> 4 if i % 2 == 0 else nib & 15
                nib = nib - 16 if nib & 8 else nib
                s = nib * scale + ((c1 * h[0] + c2 * h[1]) >> 12)
                s = max(-32768, min(32767, s))
                h[1], h[0] = h[0], s
                if n + i < total:
                    out[(n + i) * ch + k] = s
            p += 18
        n += 32
    return ch, rate, out

def main(a):
    if a[0] == "list":
        with open("disc/PS2/AFS01.AFS", "rb") as f:
            _, cnt = struct.unpack("<4sI", f.read(8))
        for e in range(cnt):
            d = afs.entry(0x10000 | e)
            (ho, hs), (bo, bs), (to, ts), (ro, rs) = pack_parts(d)
            print(e, f"hd {hs:#x} bd {bs:#x} tseq {ts:#x} req {rs:#x}", len(hd_vags(d[ho:ho + hs])), "vags")
    elif a[0] in ("pack", "packs"):
        out = a[-1]; os.makedirs(out, exist_ok=True)
        if a[0] == "pack":
            ids = [int(a[1], 0)]
        else:
            with open("disc/PS2/AFS01.AFS", "rb") as f:
                ids = range(struct.unpack("<4sI", f.read(8))[1])
        for e in ids:
            for i, rate, loop, s in pack_samples(e):
                write_wav(f"{out}/pack{e:02d}_{i:03d}{'_loop' if loop else ''}.wav", rate, s)
            print("pack", e)
    elif a[0] in ("adx", "adxs"):
        out = a[-1]; os.makedirs(out, exist_ok=True)
        if a[0] == "adx":
            ids = [int(a[1], 0)]
        else:
            with open("disc/PS2/AFS00.AFS", "rb") as f:
                ids = range(struct.unpack("<4sI", f.read(8))[1])
        for e in ids:
            ch, rate, s = decode_adx(raw_entry(0, e))
            write_wav(f"{out}/adx{e:02d}.wav", rate, s, ch)
            print("adx", e, ch, rate, len(s) // ch / rate, "s")

if __name__ == "__main__":
    main(sys.argv[1:])
