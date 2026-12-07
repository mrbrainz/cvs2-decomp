#!/usr/bin/env python3
"""P198: texture pack for the video test (video_roundtrip.sh): the Options lettering sheet (AFS02 #174) at 2x with its
palette indices reversed, so it cannot be missed. Usage: texpack_fixture.py PACK_DIR (the folder name is the id). Reads
disc/; the output is disc-derived: try/ only."""
import hashlib, json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, "..", "..")
sys.path[:0] = [os.path.join(ROOT, "tools"), HERE]
import afs, hd_pack_index, tex
from test_texpack import png

KEY = "tex/afs02_174_m10540_0"
out = os.path.abspath(sys.argv[1])
os.chdir(ROOT)
w, h, idx = next((w, h, idx) for stem, img in tex.walk(afs.archive_entry(2, 174), "afs02_174", 0) if bytes(img[:4]) == b"TIM2"
                 for k, w, h, _, idx in hd_pack_index.tim2_indices(img) if f"tex/{stem}_{k}" == KEY)
data = png(w * 2, h * 2, 3, bytes(255 - idx[y // 2 * w + x // 2] for y in range(h * 2) for x in range(w * 2)))
files = {
    KEY + ".png": data,
    "plugin.json": {"format": 1, "game": "SLUS-20246", "id": os.path.basename(out), "name": "test", "version": "1.0", "kind": "texture-pack", "texture_pack": {"scale": 2}},
    "manifest.json": {"schema": 1, "entries": {KEY: {"post_sha256": hashlib.sha256(data).hexdigest()}}},
    "index.json": {"schema": 1, "hash": "fnv1a64", "entries": hd_pack_index.build([KEY])},
}
for name, v in files.items():
    os.makedirs(os.path.dirname(os.path.join(out, name)), exist_ok=True)
    with open(os.path.join(out, name), "wb") as f:
        f.write(v if isinstance(v, bytes) else json.dumps(v).encode())
