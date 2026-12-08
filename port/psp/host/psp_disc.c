/* PSP disc intake (o32): probe DISC=, EBOOT DATA.PSAR, <game_dir>/cvs2.iso, ms0:/ISO/cvs2.iso.
 * Parses PBP DATA.PSAR + ISO9660 PVD/directory records via 64-bit sceIo (psp_disc_io.c),
 * validates SLUS_202.46, and provides port_iso_find / port_disc_image / port_disc_fopen. */
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_iso.h"
#include "port_os.h"
#include "psp_disc.h"
#include "psp_disc_io.h"
#include "psp_entry.h"

#define PBP_MAGIC 0x50425000u

static int disc_fd = -1;
static char disc_path[256];
static char disc_kind[32];
static uint64_t disc_base;
static uint64_t disc_size;

static uint32_t rd32(const unsigned char *b) {
    return (uint32_t)b[0] | ((uint32_t)b[1] << 8) | ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
}

static int io_read_exact(int fd, uint64_t off, void *dst, size_t n) {
    unsigned char *p = (unsigned char *)dst;
    size_t got = 0;
    while (got < n) {
        uint64_t cur = off + got;
        PspDiscRead a = { fd, (unsigned)cur, (unsigned)(cur >> 32), p + got, (unsigned)(n - got) };
        int r = psp_disc_io_read(&a);
        if (r <= 0) return -1;
        got += (size_t)r;
    }
    return 0;
}

/* Detect PBP header and extract DATA.PSAR base/size if present.
 * Returns 1 if valid PBP with non-empty DATA.PSAR, 0 if not a PBP or empty PSAR. */
static int pbp_psar(int fd, uint64_t file_size, uint64_t *psar_base, uint64_t *psar_size) {
    unsigned char h[40];
    uint32_t magic, off;
    if (file_size < sizeof h) return 0;
    if (io_read_exact(fd, 0, h, sizeof h) != 0) return 0;
    magic = rd32(h);
    if (magic != PBP_MAGIC) return 0;
    off = rd32(h + 36);
    if ((uint64_t)off >= file_size) return 0;
    *psar_base = (uint64_t)off;
    *psar_size = file_size - (uint64_t)off;
    return 1;
}

/* Directory entry name (`len` bytes) equals component `c` (`clen`), ignoring case, ";N" and trailing '.'. */
static int name_eq(const unsigned char *name, int len, const char *c, int clen) {
    int i;
    for (i = 0; i < len; i++) {
        if (name[i] == ';') { len = i; break; }
    }
    if (len > 0 && name[len - 1] == '.') len--;
    if (len != clen) return 0;
    for (i = 0; i < len; i++) {
        if (toupper(name[i]) != toupper((unsigned char)c[i])) return 0;
    }
    return 1;
}

static int find_in_dir(int fd, uint64_t base, uint32_t dlba, uint32_t dsize,
                       const char *c, int clen, uint32_t *lba, uint32_t *size, int *dir) {
    unsigned char sec[PORT_ISO_SECTOR];
    uint32_t s, nsec = (dsize + PORT_ISO_SECTOR - 1) / PORT_ISO_SECTOR;
    if (nsec > 4096) return -1;
    for (s = 0; s < nsec; s++) {
        int at = 0;
        if (io_read_exact(fd, base + ((uint64_t)dlba + s) * PORT_ISO_SECTOR, sec, sizeof sec) != 0)
            return -1;
        while (at < PORT_ISO_SECTOR) {
            int len = sec[at], nlen;
            if (len == 0) break;
            if (len < 34 || at + len > PORT_ISO_SECTOR) return -1;
            nlen = sec[at + 32];
            if (33 + nlen <= len && name_eq(sec + at + 33, nlen, c, clen) &&
                !(nlen == 1 && (sec[at + 33] == 0 || sec[at + 33] == 1))) {
                *lba = rd32(sec + at + 2);
                *size = rd32(sec + at + 10);
                *dir = (sec[at + 25] & 2) != 0;
                return 0;
            }
            at += len;
        }
    }
    return -1;
}

static int iso_find_fd(int fd, uint64_t base, const char *path, uint32_t *lsn, uint32_t *size) {
    unsigned char pvd[PORT_ISO_SECTOR];
    const char *comp[32];
    int clen[32], depth = 0, i, isdir = 1;
    uint32_t lba, sz;
    const char *p = path;

    if (!path) return -2;
    if (!strncmp(p, PORT_ISO_PREFIX, strlen(PORT_ISO_PREFIX))) p += strlen(PORT_ISO_PREFIX);
    else if (!strncmp(p, "cdrom0:", 7)) p += 7;
    else if (!strncmp(p, "cdrom:", 6)) p += 6;

    while (*p) {
        const char *q;
        int n;
        while (*p == '/' || *p == '\\') p++;
        if (!*p) break;
        for (q = p; *q && *q != '/' && *q != '\\' && *q != ';'; q++) {}
        n = (int)(q - p);
        if (n == 2 && p[0] == '.' && p[1] == '.') {
            if (depth) depth--;
        } else if (!(n == 1 && p[0] == '.')) {
            if (depth == 32) return -1;
            comp[depth] = p;
            clen[depth++] = n;
        }
        p = q;
        if (*p == ';') while (*p && *p != '/' && *p != '\\') p++;
    }

    if (io_read_exact(fd, base + 16ULL * PORT_ISO_SECTOR, pvd, sizeof pvd) != 0 ||
        pvd[0] != 1 || memcmp(pvd + 1, "CD001", 5) != 0) {
        return -2;
    }

    lba = rd32(pvd + 156 + 2);
    sz = rd32(pvd + 156 + 10);
    for (i = 0; i < depth; i++) {
        if (!isdir || find_in_dir(fd, base, lba, sz, comp[i], clen[i], &lba, &sz, &isdir) != 0)
            return -1;
    }
    if (i == depth && depth > 0 && !isdir) {
        if (lsn) *lsn = lba;
        if (size) *size = sz;
        return 0;
    }
    return -1;
}

static int validate_cvs2_disc(int fd, uint64_t base, uint32_t *elf_size_out) {
    uint32_t lsn = 0, sz = 0;
    unsigned char hdr[4];
    if (iso_find_fd(fd, base, "SLUS_202.46", &lsn, &sz) != 0) return -1;
    if (sz < 52) return -1;
    if (io_read_exact(fd, base + (uint64_t)lsn * PORT_ISO_SECTOR, hdr, sizeof hdr) != 0) return -1;
    if (hdr[0] != 0x7F || hdr[1] != 'E' || hdr[2] != 'L' || hdr[3] != 'F') return -1;
    if (elf_size_out) *elf_size_out = sz;
    return 0;
}

int psp_disc_open(void) {
    const char *env = getenv("DISC");
    const char *gd = psp_game_dir();
    char gd_iso[256], logbuf[256];
    struct { const char *kind; const char *path; int require_pbp; } probes[4];
    int i;

    psp_disc_close();
    snprintf(gd_iso, sizeof gd_iso, "%s/cvs2.iso", gd ? gd : "ms0:/PSP/GAME/cvs2");

    probes[0].kind = "disc_env";  probes[0].path = env;            probes[0].require_pbp = 0;
    probes[1].kind = "pbp_psar";  probes[1].path = psp_eboot_path; probes[1].require_pbp = 1;
    probes[2].kind = "game_dir";  probes[2].path = gd_iso;         probes[2].require_pbp = 0;
    probes[3].kind = "ms0_iso";   probes[3].path = "ms0:/ISO/cvs2.iso"; probes[3].require_pbp = 0;

    for (i = 0; i < 4; i++) {
        const char *p = probes[i].path;
        unsigned lo = 0, hi = 0;
        uint64_t fsz, base = 0, psz = 0;
        uint32_t elf_sz = 0;
        int fd;

        if (!p || !*p) continue;
        fd = psp_disc_io_open(p, &lo, &hi);
        if (fd < 0) continue;

        fsz = ((uint64_t)hi << 32) | lo;
        if (pbp_psar(fd, fsz, &base, &psz)) {
            fsz = psz;
        } else if (probes[i].require_pbp) {
            psp_disc_io_close(fd);
            continue;
        }

        if (validate_cvs2_disc(fd, base, &elf_sz) == 0) {
            disc_fd = fd;
            snprintf(disc_path, sizeof disc_path, "%s", p);
            snprintf(disc_kind, sizeof disc_kind, "%s", probes[i].kind);
            disc_base = base;
            disc_size = fsz;
            snprintf(logbuf, sizeof logbuf,
                     "[disc] source=%s path=%s base=0x%llx size=%u KB (SLUS_202.46 %u B)\n",
                     disc_kind, disc_path, (unsigned long long)disc_base,
                     (unsigned)(disc_size >> 10), (unsigned)elf_sz);
            psp_log(logbuf);
            psp_disc_report();
            return 0;
        }

        psp_disc_io_close(fd);
        snprintf(logbuf, sizeof logbuf, "[disc] %s (%s) is not a valid SLUS-20246 ISO9660 image\n",
                 p, probes[i].kind);
        psp_log(logbuf);
    }

    psp_log("[disc] no ISO/DATA.PSAR disc image found (falling back to loose files if present)\n");
    return -1;
}

void psp_disc_close(void) {
    if (disc_fd >= 0) {
        psp_disc_io_close(disc_fd);
        disc_fd = -1;
    }
    disc_path[0] = 0;
    disc_kind[0] = 0;
    disc_base = 0;
    disc_size = 0;
}

void psp_disc_report(void) {
    unsigned bytes = 0, us = 0;
    char b[128];
    psp_disc_io_stats(&bytes, &us);
    if (!bytes) return;
    snprintf(b, sizeof b, "[disc] %u KB in %u ms (%u KB/s)\n",
             bytes >> 10, us / 1000,
             us ? (unsigned)((unsigned long long)bytes * 1000000ULL / us >> 10) : 0);
    psp_log(b);
}

const char *psp_disc_source_kind(void) {
    return disc_kind[0] ? disc_kind : NULL;
}

uint64_t psp_disc_base_offset(void) {
    return disc_base;
}

int psp_disc_read_at(uint64_t off, void *dst, size_t n) {
    if (disc_fd < 0 || off + n > disc_size) return -1;
    return io_read_exact(disc_fd, disc_base + off, dst, n);
}

int port_iso_find(const char *image, const char *path, uint32_t *lsn, uint32_t *size) {
    int fd, own = 0, r;
    uint64_t base = 0, psz = 0;
    unsigned lo = 0, hi = 0;

    if (!image || !path) return -2;
    if (disc_fd >= 0 && !strcmp(image, disc_path)) {
        fd = disc_fd;
        base = disc_base;
    } else {
        fd = psp_disc_io_open(image, &lo, &hi);
        if (fd < 0) return -2;
        own = 1;
        pbp_psar(fd, ((uint64_t)hi << 32) | lo, &base, &psz);
    }

    r = iso_find_fd(fd, base, path, lsn, size);
    if (own) psp_disc_io_close(fd);
    return r;
}

const char *port_disc_image(void) {
    const char *e;
    if (disc_path[0]) return disc_path;
    e = getenv("PORT_DISC_IMAGE");
    return e && *e ? e : NULL;
}

/* Place of an AFS entry in the open image; < 0 = not there (use port_disc_fopen). */
int psp_disc_afs_entry(const char *path, int fid, uint64_t *off, uint32_t *size) {
    static struct { char path[64]; uint64_t base; uint32_t count; } c[4];
    static int next;
    unsigned char h[8];
    int i;
    if (disc_fd < 0 || fid < 0 || strlen(path) >= sizeof c[0].path || strncmp(path, PORT_ISO_PREFIX, strlen(PORT_ISO_PREFIX))) return -1;
    for (i = 0; i < 4 && strcmp(c[i].path, path); i++) {}
    if (i == 4) {
        const char *image = port_disc_image();
        uint32_t lsn = 0, sz = 0;
        if (!image || strcmp(image, disc_path) || port_iso_find(image, path, &lsn, &sz) != 0) return -1;
        if (psp_disc_read_at((uint64_t)lsn * 2048u, h, 8) || memcmp(h, "AFS", 4)) return -1;
        i = next++ & 3;
        strcpy(c[i].path, path);
        c[i].base = (uint64_t)lsn * 2048u;
        c[i].count = rd32(h + 4);
    }
    if ((uint32_t)fid >= c[i].count || psp_disc_read_at(c[i].base + 8u + 8u * (unsigned)fid, h, 8)) return -1;
    *off = c[i].base + rd32(h);
    *size = rd32(h + 4);
    return 0;
}

FILE *port_disc_fopen(const char *path, int64_t *base, int64_t *size) {
    FILE *f;
    if (!path) return NULL;
    if (!strncmp(path, PORT_ISO_PREFIX, strlen(PORT_ISO_PREFIX))) {
        uint32_t lsn = 0, sz = 0;
        const char *image = port_disc_image();
        uint64_t img_base = 0;
        if (!image || port_iso_find(image, path, &lsn, &sz) != 0) return NULL;
        if (disc_fd >= 0 && !strcmp(image, disc_path)) {
            img_base = disc_base;
        } else {
            unsigned lo = 0, hi = 0;
            uint64_t psz = 0;
            int fd = psp_disc_io_open(image, &lo, &hi);
            if (fd >= 0) {
                pbp_psar(fd, ((uint64_t)hi << 32) | lo, &img_base, &psz);
                psp_disc_io_close(fd);
            }
        }
        if (!(f = fopen(image, "rb"))) return NULL;
        if (base) *base = (int64_t)img_base + (int64_t)lsn * PORT_ISO_SECTOR;
        if (size) *size = (int64_t)sz;
        return f;
    }
    if (!(f = fopen(path, "rb"))) return NULL;
    if (base) *base = 0;
    if (size) {
        port_fseek64(f, 0, SEEK_END);
        *size = port_ftell64(f);
    }
    return f;
}
