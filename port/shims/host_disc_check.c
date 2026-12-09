/* P206: the native player's disc check, as the recomp's check_disc_image (P97, git show 0069085d:port/recomp/
   disc_image.cpp) did it. The launcher (port/launcher/src/lib.rs check_disc) applies the same rule.

   A disc is an ISO 9660 image or the folder the disc was copied to (holding SLUS_202.46 and PS2/). Refused, in this
   order: not ISO 9660 (an image), no SLUS_202.46, no PS2/AFS00..03.AFS, a SLUS_202.46 whose SHA-256 is not the
   retail SLUS-20246 executable's. For an accepted image, port_disc_identify hashes the whole image (about 0.5 s for
   the 214 MiB disc) to name it: the Redump image or an unrecognised one with the retail executable (runs; its data may
   differ, UNVERIFIED). Linked by the native host (tools/wasm_native.sh) and test_host_iso; no SDL, no guest state. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "port_iso.h"
#include "port_os.h"

const char port_retail_elf_sha256[] = "46ab088ecadb7b4542c397bdd63747931260dbc040f08fa2fca8593e3e1dad2d";
const char port_redump_image_sha256[] = "61d80f0729e40ac9d598fcd3d9adadd6edbbb385b7c11defb109e076b889a7b8";

/* ---- SHA-256 (FIPS 180-4) ------------------------------------------------------------------------------ */

static const uint32_t K[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2,
};

typedef struct { uint32_t h[8]; uint64_t len; unsigned char buf[64]; size_t n; } Sha256;

#define ROR(x, r) (((x) >> (r)) | ((x) << (32 - (r))))

static void sha_block(Sha256 *s, const unsigned char *p) {
    uint32_t w[64], a, b, c, d, e, f, g, h, t1, t2;
    int i;
    for (i = 0; i < 16; i++) w[i] = (uint32_t)p[4 * i] << 24 | (uint32_t)p[4 * i + 1] << 16 | (uint32_t)p[4 * i + 2] << 8 | p[4 * i + 3];
    for (; i < 64; i++) {
        uint32_t s0 = ROR(w[i - 15], 7) ^ ROR(w[i - 15], 18) ^ (w[i - 15] >> 3);
        uint32_t s1 = ROR(w[i - 2], 17) ^ ROR(w[i - 2], 19) ^ (w[i - 2] >> 10);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    a = s->h[0]; b = s->h[1]; c = s->h[2]; d = s->h[3]; e = s->h[4]; f = s->h[5]; g = s->h[6]; h = s->h[7];
    for (i = 0; i < 64; i++) {
        t1 = h + (ROR(e, 6) ^ ROR(e, 11) ^ ROR(e, 25)) + ((e & f) ^ (~e & g)) + K[i] + w[i];
        t2 = (ROR(a, 2) ^ ROR(a, 13) ^ ROR(a, 22)) + ((a & b) ^ (a & c) ^ (b & c));
        h = g; g = f; f = e; e = d + t1; d = c; c = b; b = a; a = t1 + t2;
    }
    s->h[0] += a; s->h[1] += b; s->h[2] += c; s->h[3] += d; s->h[4] += e; s->h[5] += f; s->h[6] += g; s->h[7] += h;
}

static void sha_init(Sha256 *s) {
    static const uint32_t h0[8] = { 0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19 };
    memcpy(s->h, h0, sizeof h0);
    s->len = 0;
    s->n = 0;
}

static void sha_update(Sha256 *s, const void *data, size_t n) {
    const unsigned char *p = data;
    s->len += n;
    if (s->n) {
        size_t k = 64 - s->n < n ? 64 - s->n : n;
        memcpy(s->buf + s->n, p, k);
        s->n += k; p += k; n -= k;
        if (s->n < 64) return;
        sha_block(s, s->buf);
        s->n = 0;
    }
    for (; n >= 64; p += 64, n -= 64) sha_block(s, p);
    memcpy(s->buf, p, n);
    s->n = n;
}

static void sha_hex(Sha256 *s, char out[65]) {
    uint64_t bits = s->len * 8;
    unsigned char pad[72] = { 0x80 };
    size_t padn = (s->n < 56 ? 56 : 120) - s->n;
    int i;
    for (i = 0; i < 8; i++) pad[padn + i] = (unsigned char)(bits >> (56 - 8 * i));
    sha_update(s, pad, padn + 8);
    for (i = 0; i < 8; i++) snprintf(out + 8 * i, 9, "%08x", s->h[i]);
}

void port_sha256_hex(const void *data, size_t n, char out[65]) {
    Sha256 s;
    sha_init(&s);
    sha_update(&s, data, n);
    sha_hex(&s, out);
}

/* SHA-256 of n bytes at offset off of path (n < 0: to the end); 0 on success */
static int sha256_range(const char *path, int64_t off, int64_t n, char out[65]) {
    static unsigned char buf[1 << 20];
    FILE *f = fopen(path, "rb");
    Sha256 s;
    if (!f) return -1;
    if (port_fseek64(f, off, SEEK_SET)) { fclose(f); return -1; }
    sha_init(&s);
    while (n) {
        size_t want = n < 0 || n > (int64_t)sizeof buf ? sizeof buf : (size_t)n;
        size_t got = fread(buf, 1, want, f);
        if (!got) break;
        sha_update(&s, buf, got);
        if (n > 0) n -= (int64_t)got;
    }
    fclose(f);
    if (n > 0) return -1;
    sha_hex(&s, out);
    return 0;
}

/* ---- the check ----------------------------------------------------------------------------------------- */

static const char *const afs_files[] = { "PS2/AFS00.AFS", "PS2/AFS01.AFS", "PS2/AFS02.AFS", "PS2/AFS03.AFS" };

static int is_dir(const char *p) { struct stat st; return !stat(p, &st) && (st.st_mode & S_IFMT) == S_IFDIR; }
static int is_file(const char *p) { struct stat st; return !stat(p, &st) && (st.st_mode & S_IFMT) == S_IFREG; }

int port_disc_check(const char *disc, char *msg, size_t n) {
    char path[2048], hash[65];
    uint32_t lsn = 0, size = 0;
    int i, r;
    if (is_dir(disc)) {
        snprintf(path, sizeof path, "%s/PS2", disc);
        if (!is_dir(path)) { snprintf(msg, n, "%s has no PS2 folder: pick the disc image (.iso) or the folder the disc was copied to", disc); return -1; }
        snprintf(path, sizeof path, "%s/SLUS_202.46", disc);
        if (!is_file(path)) { snprintf(msg, n, "%s has no SLUS_202.46: only Capcom vs. SNK 2 (SLUS-20246, NTSC-U) is supported", disc); return -1; }
        for (i = 0; i < 4; i++) {
            snprintf(path, sizeof path, "%s/%s", disc, afs_files[i]);
            if (!is_file(path)) { snprintf(msg, n, "%s has no %s: incomplete copy of the disc", disc, afs_files[i]); return -1; }
        }
        snprintf(path, sizeof path, "%s/SLUS_202.46", disc);
        if (sha256_range(path, 0, -1, hash)) { snprintf(msg, n, "cannot read %s", path); return -1; }
    } else {
        r = port_iso_find(disc, "SLUS_202.46", &lsn, &size);
        if (r == -2) { snprintf(msg, n, "%s is not a disc image (ISO 9660) or cannot be read", disc); return -1; }
        if (r) { snprintf(msg, n, "%s has no SLUS_202.46: only Capcom vs. SNK 2 (SLUS-20246, NTSC-U) is supported", disc); return -1; }
        for (i = 0; i < 4; i++)
            if (port_iso_find(disc, afs_files[i], NULL, NULL)) { snprintf(msg, n, "%s has no %s: incomplete image", disc, afs_files[i]); return -1; }
        if (sha256_range(disc, (int64_t)lsn * PORT_ISO_SECTOR, size, hash)) { snprintf(msg, n, "cannot read SLUS_202.46 in %s", disc); return -1; }
    }
    if (strcmp(hash, port_retail_elf_sha256)) {
        snprintf(msg, n, "%s: its SLUS_202.46 is not the retail SLUS-20246 executable (SHA-256 %s). Patched or other-region discs are not supported", disc, hash);
        return -1;
    }
    snprintf(msg, n, "retail SLUS-20246 executable");
    return 0;
}

int port_disc_identify(const char *disc, char *msg, size_t n) {
    char hash[65];
    if (is_dir(disc)) { snprintf(msg, n, "SLUS-20246 disc folder (retail executable)"); return 0; }
    if (sha256_range(disc, 0, -1, hash)) { snprintf(msg, n, "cannot read %s", disc); return -1; }
    if (!strcmp(hash, port_redump_image_sha256)) { snprintf(msg, n, "SLUS-20246 retail image (Redump)"); return 1; }
    snprintf(msg, n, "unrecognised SLUS-20246 image (retail executable, image SHA-256 %s; data may differ, behaviour UNVERIFIED)", hash);
    return 0;
}
