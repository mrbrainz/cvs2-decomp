/* Host tests for the asset loader (host_asset.c). Fixtures are synthetic: tools/gen_asset_fixtures.py builds a
   TIM2 and an AMO in memory and exports them with tools/tex.py ptx / tools/clay.py pmd (no disc data). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_gfx.h"
#include "port_asset.h"

static int fails;
#define CHECK(c) do { if (!(c)) { fprintf(stderr, "%s:%d: CHECK(%s) failed\n", __FILE__, __LINE__, #c); fails++; } } while (0)

void *flPS2GetSystemBuffAdrs(int h);

static unsigned char *slurp(const char *path, size_t *len) {
    FILE *f = fopen(path, "rb");
    unsigned char *b;
    if (!f) return 0;
    fseek(f, 0, SEEK_END); *len = (size_t)ftell(f); fseek(f, 0, SEEK_SET);
    b = malloc(*len);
    if (fread(b, 1, *len, f) != *len) { free(b); b = 0; }
    fclose(f);
    return b;
}

static void test_ptx(const char *dir, unsigned *h) {
    char path[512];
    unsigned char *pix, *pal;
    size_t len, i;
    unsigned char *buf;
    snprintf(path, sizeof path, "%s/syn.ptx", dir);
    CHECK(port_load_ptx_file(path, h, 8) == 4);
    /* 8-bit: texture + palette, psm T8 / CT32 16x16; CSM1 undone (entry 8 <- file 16, 16 <- 8) */
    CHECK((h[0] & 0xFFFF) && (h[0] >> 16));
    pix = port_texture_pixels(h[0] & 0xFFFF);
    CHECK(pix && pix[3] == 3 && pix[32 + 1] == 2);
    CHECK(flTexture[(h[0] & 0xFFFF) - 1].psm == 0x13 && flTexture[(h[0] & 0xFFFF) - 1].width == 32);
    {
        FLTexture *p = &flPalette[(h[0] >> 16) - 1];
        CHECK(p->psm == 0 && p->width == 16 && p->height == 16);
        pal = flPS2GetSystemBuffAdrs(p->mem);
        CHECK(pal[0] == 0 && pal[7 * 4] == 7 && pal[8 * 4] == 16 && pal[16 * 4] == 8 && pal[24 * 4] == 24);
        CHECK(pal[8 * 4 + 3] == 0x80);   /* CLUT alpha stays PS2-scaled */
    }
    /* 4-bit 64x32, 16-bit CLUT of 16 */
    CHECK((h[1] & 0xFFFF) && (h[1] >> 16));
    CHECK(flTexture[(h[1] & 0xFFFF) - 1].psm == 0x14 && flTexture[(h[1] & 0xFFFF) - 1].width == 64);
    pix = port_texture_pixels(h[1] & 0xFFFF);
    CHECK(pix && pix[0] == 0x10 && pix[1] == 0x32);
    {
        FLTexture *p = &flPalette[(h[1] >> 16) - 1];
        CHECK(p->psm == 2 && p->width == 8 && p->height == 2);
        pal = flPS2GetSystemBuffAdrs(p->mem);
        CHECK(pal[10] == 5 && pal[11] == 0x80);
    }
    /* 32-bit direct: no palette, alpha round-trips through flPS2ConvertAlpha (0x80/0x40/0) */
    CHECK((h[2] & 0xFFFF) && !(h[2] >> 16));
    pix = port_texture_pixels(h[2] & 0xFFFF);
    CHECK(pix && pix[0] == 0 && pix[3] == 0x80 && pix[4 + 0] == 1 && pix[4 + 3] == 0x40 && pix[8 + 3] == 0);
    CHECK(pix[(32 * 5 + 2) * 4 + 1] == 5 && pix[(32 * 5 + 2) * 4 + 2] == 7);
    /* 16x16: flib rejects sizes below 32 -> 0 */
    CHECK(h[3] == 0);

    /* malformed: truncated and bad magic */
    buf = slurp(path, &len);
    CHECK(buf != 0);
    if (buf) {
        unsigned tmp[8];
        int before = flCTNum;
        for (i = 9; i < len; i += len / 7) CHECK(port_load_ptx(buf, i, tmp, 0) == -1);
        buf[0] = 'X';
        CHECK(port_load_ptx(buf, len, tmp, 8) == -1);
        CHECK(flCTNum == before);
        free(buf);
    }
}

static void test_pmd(const char *dir, const unsigned *h) {
    char path[512];
    unsigned char *buf;
    size_t len, i;
    PortPmd m;
    unsigned handles[2];
    snprintf(path, sizeof path, "%s/syn.pmd", dir);
    buf = slurp(path, &len);
    CHECK(buf != 0);
    if (!buf) return;
    CHECK(port_load_pmd(buf, len, &m) == 1);
    CHECK(m.n_tex == 2 && m.tex[1].index == 7 && m.tex[1].w == 64 && m.tex[1].h == 32);
    CHECK(m.n_mat == 2 && m.mat[0].texture == 7 && m.mat[1].texture == -1);
    CHECK(m.mat[0].diffuse[0] == 1.0f && m.mat[0].diffuse[2] == 0.25f && m.mat[0].power == 10.0f && m.mat[1].diffuse[0] == 0.5f);
    CHECK(m.n_mesh == 1 && m.mesh[0].n_vtx == 4 && m.mesh[0].n_tri == 2 && m.mesh[0].flags == 2);
    CHECK(m.mesh[0].vtx[3].pos[0] == 1.0f && m.mesh[0].vtx[3].pos[1] == 1.0f && m.mesh[0].vtx[3].st[1] == 1.0f);
    /* strip 0 1 2 3 -> (0,1,2), (2,1,3); material = matlist[primmat[0]] = 1 */
    CHECK(m.mesh[0].tri[0].v[0] == 0 && m.mesh[0].tri[0].v[2] == 2 && m.mesh[0].tri[0].material == 1);
    CHECK(m.mesh[0].tri[1].v[0] == 2 && m.mesh[0].tri[1].v[1] == 1 && m.mesh[0].tri[1].v[2] == 3);
    /* AMO texture records [3, 7] -> handles[0], handles[1]; material 0 uses index 7 */
    handles[0] = h[0]; handles[1] = h[1];
    CHECK(port_pmd_bind(&m, handles, 2) == 1);
    CHECK(m.mat[0].handle == h[1] && m.mat[1].handle == 0);
    CHECK(port_pmd_bind(&m, handles, 1) == 0 && m.mat[0].handle == 0);
    port_free_pmd(&m);
    for (i = 16; i < len; i += 13) {
        CHECK(port_load_pmd(buf, i, &m) == 0);
        CHECK(m.mat == 0 && m.mesh == 0);
    }
    buf[len - 16] = 9;   /* first index of the last triangle out of range */
    CHECK(port_load_pmd(buf, len, &m) == 0);
    free(buf);
}

int main(int argc, char **argv) {
    const char *dir = argc > 1 ? argv[1] : "build/fixtures";
    unsigned h[8] = {0};
    int before = flCTNum;
    test_ptx(dir, h);
    test_pmd(dir, h);
    port_release_ptx(h, 4);
    CHECK(flCTNum == before);
    if (fails) { fprintf(stderr, "test_host_asset: %d failures\n", fails); return 1; }
    puts("test_host_asset: OK");
    return 0;
}
