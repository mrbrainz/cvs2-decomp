/* Host asset loader: PTX texture sets (tools/tex.py ptx) -> flTexture/flPalette handles via
 * flCreateTextureFromMemory, and PMD models (tools/clay.py pmd) with material -> texture handle binding.
 * All reads are bounds-checked; nothing here knows about the disc. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_gfx.h"
#include "port_asset.h"

static uint32_t rd32(const unsigned char *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }
static uint16_t rd16(const unsigned char *p) { return (uint16_t)(p[0] | p[1] << 8); }

/* Expected thd pixel/CLUT bytes for a format, -1 if the format is not one flCreateTextureFromMemory takes. */
static int thd_sizes(int w, int h, uint32_t fmt, size_t *px, size_t *clut) {
    int bpp = fmt & 0xF;
    switch (fmt & ~0xFu) {
    case 0x00: if (bpp < 2 || bpp > 4) return -1; *px = (size_t)w * (size_t)h * (size_t)bpp; *clut = 0; return 0;
    case 0x10: if (bpp < 2 || bpp > 4) return -1; *px = (size_t)w * (size_t)h / 2; *clut = 16u * (unsigned)bpp; return 0;
    case 0x20: if (bpp < 2 || bpp > 4) return -1; *px = (size_t)w * (size_t)h; *clut = 256u * (unsigned)bpp; return 0;
    }
    return -1;
}

int port_load_ptx(const void *buf, size_t len, unsigned *out, int max) {
    const unsigned char *b = buf;
    size_t p = 8;
    uint32_t n, i;
    if (len < 8 || memcmp(b, "PTX1", 4)) return -1;
    n = rd32(b + 4);
    for (i = 0; i < n; i++) {
        int w, h;
        uint32_t fmt, npx, nclut;
        size_t epx, eclut;
        if (p + 16 > len) return -1;
        w = rd16(b + p); h = rd16(b + p + 2);
        fmt = rd32(b + p + 4); npx = rd32(b + p + 8); nclut = rd32(b + p + 12);
        p += 16;
        if (npx > len - p || nclut > len - p - npx) return -1;
        if (thd_sizes(w, h, fmt, &epx, &eclut) || epx != npx || eclut != nclut) {
            fprintf(stderr, "port_load_ptx: picture %u: bad format %#x / sizes\n", i, fmt);
            return -1;
        }
        if ((int)i < max) {
            unsigned hnd = 0;
            if (flPS2GetTextureBuffWidth(w) >= 5 && (1 << flPS2GetTextureBuffWidth(w)) == w && w <= 1024 &&
                flPS2GetTextureBuffWidth(h) >= 5 && (1 << flPS2GetTextureBuffWidth(h)) == h && h <= 1024) {
                /* thd wants the CLUT right after the pixels (plMEMSetPaletteContextFromThd); PTX stores it so,
                   but copy so 32-bit alpha conversion never touches the caller's buffer */
                unsigned char *tmp = malloc(npx + nclut ? npx + nclut : 1);
                FLThd thd;
                if (tmp) {
                    memcpy(tmp, b + p, npx + nclut);
                    thd.w = (int16_t)w; thd.h = (int16_t)h; thd.format = fmt; thd.pixels = tmp;
                    hnd = flCreateTextureFromMemory(&thd, 0);
                    free(tmp);
                } else {
                    fprintf(stderr, "port_load_ptx: picture %u: out of memory\n", i);
                }
            } else {
                fprintf(stderr, "port_load_ptx: picture %u: %dx%d not a 32..1024 power of two\n", i, w, h);
            }
            out[i] = hnd;
        }
        p += npx + nclut;
        p += -p & 3;
    }
    return (int)n;
}

int port_load_ptx_file(const char *path, unsigned *out, int max) {
    FILE *f = fopen(path, "rb");
    long len;
    void *buf;
    int r = -1;
    if (!f) return -1;
    if (fseek(f, 0, SEEK_END) == 0 && (len = ftell(f)) > 0 && fseek(f, 0, SEEK_SET) == 0 &&
        (buf = malloc((size_t)len))) {
        if (fread(buf, 1, (size_t)len, f) == (size_t)len) r = port_load_ptx(buf, (size_t)len, out, max);
        free(buf);
    }
    fclose(f);
    return r;
}

void port_release_ptx(const unsigned *handles, int n) {
    int i;
    for (i = 0; i < n; i++) {
        if (handles[i] & 0xFFFF) flReleaseTextureHandle(handles[i] & 0xFFFF);
        if (handles[i] >> 16) flReleasePaletteHandle(handles[i] >> 16);
    }
}

void port_free_pmd(PortPmd *m) {
    uint32_t i;
    if (m->mesh)
        for (i = 0; i < m->n_mesh; i++) { free(m->mesh[i].vtx); free(m->mesh[i].tri); }
    free(m->tex); free(m->mat); free(m->mesh);
    memset(m, 0, sizeof *m);
}

static int need(size_t p, size_t n, size_t each, size_t len) { return each && n <= (len - p) / each; }

int port_load_pmd(const void *buf, size_t len, PortPmd *m) {
    const unsigned char *b = buf;
    size_t p = 16;
    uint32_t i, j;
    memset(m, 0, sizeof *m);
    if (len < 16 || memcmp(b, "PMD1", 4)) return 0;
    m->n_tex = rd32(b + 4); m->n_mat = rd32(b + 8); m->n_mesh = rd32(b + 12);
    if (!need(p, m->n_tex, 12, len)) goto bad;
    m->tex = calloc(m->n_tex + 1, sizeof *m->tex);
    for (i = 0; i < m->n_tex; i++, p += 12) {
        m->tex[i].index = rd32(b + p); m->tex[i].w = rd32(b + p + 4); m->tex[i].h = rd32(b + p + 8);
    }
    if (!need(p, m->n_mat, 56, len)) goto bad;
    m->mat = calloc(m->n_mat + 1, sizeof *m->mat);
    for (i = 0; i < m->n_mat; i++, p += 56) {
        memcpy(m->mat[i].diffuse, b + p, 52);   /* 13 little-endian floats (host is LE) */
        m->mat[i].texture = (int32_t)rd32(b + p + 52);
    }
    if (!need(p, m->n_mesh, 12, len)) goto bad;
    m->mesh = calloc(m->n_mesh + 1, sizeof *m->mesh);
    for (i = 0; i < m->n_mesh; i++) {
        PortPmdMesh *s = &m->mesh[i];
        if (!need(p, 1, 12, len)) goto bad;
        s->n_vtx = rd32(b + p); s->n_tri = rd32(b + p + 4); s->flags = rd32(b + p + 8);
        p += 12;
        if (!need(p, s->n_vtx, 32, len)) goto bad;
        s->vtx = malloc((s->n_vtx + 1) * sizeof *s->vtx);
        if (!s->vtx) goto bad;
        memcpy(s->vtx, b + p, (size_t)s->n_vtx * 32);
        p += (size_t)s->n_vtx * 32;
        if (!need(p, s->n_tri, 16, len)) goto bad;
        s->tri = malloc((s->n_tri + 1) * sizeof *s->tri);
        if (!s->tri) goto bad;
        for (j = 0; j < s->n_tri; j++, p += 16) {
            int k;
            for (k = 0; k < 3; k++) {
                s->tri[j].v[k] = rd32(b + p + 4 * k);
                if (s->tri[j].v[k] >= s->n_vtx) goto bad;
            }
            s->tri[j].material = rd32(b + p + 12);
        }
    }
    return 1;
bad:
    fprintf(stderr, "port_load_pmd: malformed at %#zx\n", p);
    port_free_pmd(m);
    return 0;
}

int port_pmd_bind(PortPmd *m, const unsigned *handles, int n) {
    uint32_t i, k;
    int bound = 0;
    for (i = 0; i < m->n_mat; i++) {
        m->mat[i].handle = 0;
        if (m->mat[i].texture < 0) continue;
        for (k = 0; k < m->n_tex && (int)k < n; k++)
            if (m->tex[k].index == (uint32_t)m->mat[i].texture) { m->mat[i].handle = handles[k]; bound += handles[k] != 0; break; }
    }
    return bound;
}
