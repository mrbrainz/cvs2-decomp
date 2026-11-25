/* P97: ISO 9660 lookups in the user's disc image (port/include/port_iso.h). Primary volume descriptor at sector
   16 ("\1CD001"), root directory record at PVD+156; directory records: length, extent LBA (LE u32 at +2), data
   length (LE u32 at +10), flags (+25, bit 1 directory), name length (+32), name (+33). Records never cross a
   sector; a zero length byte skips to the next sector. */
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "port_iso.h"
#include "port_os.h"

static uint32_t rd32(const unsigned char *b) {
    return (uint32_t)b[0] | (uint32_t)b[1] << 8 | (uint32_t)b[2] << 16 | (uint32_t)b[3] << 24;
}

static int read_at(FILE *f, int64_t off, void *buf, size_t n) {
    return port_fseek64(f, off, SEEK_SET) == 0 && fread(buf, 1, n, f) == n ? 0 : -1;
}

/* Directory entry name (`len` bytes) equals component `c` (`clen`), ignoring case, ";N" and a trailing '.'. */
static int name_eq(const unsigned char *name, int len, const char *c, int clen) {
    int i;
    for (i = 0; i < len; i++) if (name[i] == ';') { len = i; break; }
    if (len > 0 && name[len - 1] == '.') len--;
    if (len != clen) return 0;
    for (i = 0; i < len; i++) if (toupper(name[i]) != toupper((unsigned char)c[i])) return 0;
    return 1;
}

/* Find component `c` in the directory extent (lba, size). 0 with the lba, size and dir outputs set, else -1. */
static int find_in_dir(FILE *f, uint32_t dlba, uint32_t dsize, const char *c, int clen,
                       uint32_t *lba, uint32_t *size, int *dir) {
    unsigned char sec[PORT_ISO_SECTOR];
    uint32_t s, nsec = (dsize + PORT_ISO_SECTOR - 1) / PORT_ISO_SECTOR;
    if (nsec > 4096) return -1;  /* a CD directory is a few sectors; refuse a corrupt length */
    for (s = 0; s < nsec; s++) {
        int at = 0;
        if (read_at(f, ((int64_t)dlba + s) * PORT_ISO_SECTOR, sec, sizeof sec)) return -1;
        while (at < PORT_ISO_SECTOR) {
            int len = sec[at], nlen;
            if (len == 0) break;
            if (len < 34 || at + len > PORT_ISO_SECTOR) return -1;
            nlen = sec[at + 32];
            if (33 + nlen <= len && name_eq(sec + at + 33, nlen, c, clen) &&
                !(nlen == 1 && (sec[at + 33] == 0 || sec[at + 33] == 1))) {
                *lba = rd32(sec + at + 2); *size = rd32(sec + at + 10); *dir = (sec[at + 25] & 2) != 0;
                return 0;
            }
            at += len;
        }
    }
    return -1;
}

int port_iso_find(const char *image, const char *path, uint32_t *lsn, uint32_t *size) {
    unsigned char pvd[PORT_ISO_SECTOR];
    const char *comp[32];
    int clen[32], depth = 0, i, isdir = 1, r = -1;
    uint32_t lba, sz;
    const char *p = path;
    FILE *f;
    if (!image || !path) return -2;
    if (!strncmp(p, PORT_ISO_PREFIX, strlen(PORT_ISO_PREFIX))) p += strlen(PORT_ISO_PREFIX);
    else if (!strncmp(p, "cdrom0:", 7)) p += 7;
    else if (!strncmp(p, "cdrom:", 6)) p += 6;
    while (*p) {  /* split into components, resolving . and .. */
        const char *q;
        int n;
        while (*p == '/' || *p == '\\') p++;
        if (!*p) break;
        for (q = p; *q && *q != '/' && *q != '\\' && *q != ';'; q++) {}
        n = (int)(q - p);
        if (n == 2 && p[0] == '.' && p[1] == '.') { if (depth) depth--; }
        else if (!(n == 1 && p[0] == '.')) {
            if (depth == 32) return -1;
            comp[depth] = p; clen[depth++] = n;
        }
        p = q;
        if (*p == ';') while (*p && *p != '/' && *p != '\\') p++;
    }
    if (!(f = fopen(image, "rb"))) return -2;
    if (read_at(f, 16LL * PORT_ISO_SECTOR, pvd, sizeof pvd) || pvd[0] != 1 || memcmp(pvd + 1, "CD001", 5)) {
        fclose(f);
        return -2;
    }
    lba = rd32(pvd + 156 + 2); sz = rd32(pvd + 156 + 10);
    for (i = 0; i < depth; i++) {
        if (!isdir || find_in_dir(f, lba, sz, comp[i], clen[i], &lba, &sz, &isdir)) break;
    }
    if (i == depth && depth > 0 && !isdir) {
        if (lsn) *lsn = lba;
        if (size) *size = sz;
        r = 0;
    }
    fclose(f);
    return r;
}

const char *port_disc_image(void) {
    const char *e = getenv("PORT_DISC_IMAGE");
    return e && *e ? e : 0;
}

FILE *port_disc_fopen(const char *path, int64_t *base, int64_t *size) {
    FILE *f;
    if (!strncmp(path, PORT_ISO_PREFIX, strlen(PORT_ISO_PREFIX))) {
        uint32_t lsn, n;
        const char *image = port_disc_image();
        if (!image || port_iso_find(image, path, &lsn, &n) || !(f = fopen(image, "rb"))) return 0;
        if (base) *base = (int64_t)lsn * PORT_ISO_SECTOR;
        if (size) *size = n;
        return f;
    }
    if (!(f = fopen(path, "rb"))) return 0;
    if (base) *base = 0;
    if (size) { port_fseek64(f, 0, SEEK_END); *size = port_ftell64(f); }
    return f;
}
