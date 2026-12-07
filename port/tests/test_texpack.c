/* P198: driver of tools/wasm_host_texpack.c for tools/test_texpack.py, which makes the fixtures and checks the output.
 *  test_texpack png FILE OUT                              decoded texels (RGBA8 or indices); exit 3 + reason when refused
 *  test_texpack make SAVE STRIDE PSM RX RY RW RH CPSM PASSES PIX CLUT OUT   exit 3 = no match, 4 = no usable image */
#include "wasm_host_texpack.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint8_t *load(const char *p, size_t *n) {
    FILE *f = fopen(p, "rb");
    uint8_t *b = malloc(1 << 24);
    if (!f || !b) exit(9);
    *n = fread(b, 1, 1 << 24, f);
    fclose(f);
    return b;
}
static void save(const char *p, const void *d, size_t n) { FILE *f = fopen(p, "wb"); if (!f || fwrite(d, 1, n, f) != n || fclose(f)) exit(9); }

int main(int c, char **v) {
    size_t n;
    if (c == 4 && !strcmp(v[1], "png")) {
        TexPackPng g;
        uint8_t *d = load(v[2], &n), *e = malloc(n ? n : 1);   /* exact size, so a sanitizer sees reads past the end */
        memcpy(e, d, n);
        const char *err = texpack_png(e, n, &g);
        if (err) { puts(err); return 3; }
        save(v[3], g.rgba ? (void *)g.rgba : g.idx, (size_t)g.w * g.h * (g.rgba ? 4 : 1));
        return 0;
    }
    if (c == 14 && !strcmp(v[1], "make")) {
        const int rw = atoi(v[7]), rh = atoi(v[8]), k = texpack_load(v[2], NULL);
        uint32_t *px = NULL;
        TexPackTex *t = texpack_match(load(v[11], &n), atoi(v[3]), atoi(v[4]), atoi(v[5]), atoi(v[6]), rw, rh, load(v[12], &n), atoi(v[9]));
        int r;
        if (!t) return 3;
        while (!(r = texpack_make(t, atoi(v[10]), &px))) {}
        if (r < 0) return 4;
        save(v[13], px, (size_t)rw * k * rh * k * 4);
        free(px); texpack_drop(t); texpack_unload();
        return 0;
    }
    return 2;
}
