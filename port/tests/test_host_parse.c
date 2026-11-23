/* TD-027: malformed input for the host parsers (AFS tables via ADXF, PTX, sound packs) and
   memory-card paths that try to climb out of the card root with "..". Synthetic files only. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "test_compat.h"
#include "port_snd.h"

void *ADXF_OpenAfs(int, int); int ADXF_ReadNw(void *, int, void *); int ADXF_GetStat(void *); int ADXF_Close(void *);
int port_load_ptx(const void *, size_t, unsigned *, int);
int sceMcInit(void); int sceMcSync(int, int *, int *); int sceMcGetInfo(int, int, int *, int *, int *); int sceMcMkdir(int, int, const char *); int sceMcChdir(int, int, const char *, char *);
int sceMcOpen(int, int, const char *, int); int sceMcWrite(int, const void *, int); int sceMcClose(int);

static int fails;
#define CHECK(c) do { if (!(c)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)

static void put32(unsigned char *b, unsigned v) { b[0] = v; b[1] = v >> 8; b[2] = v >> 16; b[3] = v >> 24; }
static void write_file(const char *dir, const char *name, const void *b, size_t n) {
    char p[600]; FILE *f; snprintf(p, sizeof p, "%s/%s", dir, name);
    f = fopen(p, "wb"); fwrite(b, 1, n, f); fclose(f);
}
static int exists(const char *p) { struct stat st; return stat(p, &st) == 0; }
static int mc(int *res) { int cmd; return sceMcSync(0, &cmd, res); }

static void test_afs(const char *dir) {
    unsigned char b[64] = { 'A', 'F', 'S', 0 }, buf[2048];
    void *h;
    write_file(dir, "AFS10.AFS", "AFS", 3);                     /* shorter than the 8-byte header */
    CHECK(ADXF_OpenAfs(10, 0) == 0);
    memcpy(b, "XFS", 4); put32(b + 4, 1); put32(b + 8, 0x10); put32(b + 12, 4);
    write_file(dir, "AFS11.AFS", b, 16);                        /* bad magic */
    CHECK(ADXF_OpenAfs(11, 0) == 0);
    memcpy(b, "AFS", 4); put32(b + 4, 1000);
    write_file(dir, "AFS12.AFS", b, 16);                        /* count says 1000, table holds one entry */
    CHECK(ADXF_OpenAfs(12, 5) == 0);
    CHECK(ADXF_OpenAfs(12, -1) == 0);
    CHECK(ADXF_OpenAfs(12, 1000) == 0);
    put32(b + 4, 1); put32(b + 8, 0x10000); put32(b + 12, 4096);
    write_file(dir, "AFS13.AFS", b, 16);                        /* entry points past the end of the file */
    h = ADXF_OpenAfs(13, 0);
    CHECK(h != 0);
    if (h) {
        memset(buf, 0xEE, sizeof buf);
        ADXF_ReadNw(h, 1, buf);
        CHECK(ADXF_GetStat(h) != 3);                            /* not READEND: the data is not there */
        CHECK(buf[0] == 0 && buf[2047] == 0);                   /* zero-filled, no stale bytes */
        ADXF_Close(h);
    }
}

static void test_ptx(void) {
    unsigned char b[64] = { 'P', 'T', 'X', '1' };
    unsigned out[4];
    put32(b + 4, 0xFFFFFFFFu);                                  /* huge picture count, no entries */
    CHECK(port_load_ptx(b, 8, out, 4) == -1);
    put32(b + 4, 1);
    b[8] = 32; b[10] = 32; put32(b + 12, 0x13); put32(b + 16, 0xFFFFFFF0u); put32(b + 20, 0);
    CHECK(port_load_ptx(b, 24, out, 4) == -1);                  /* pixel size past the buffer */
    put32(b + 16, 4); put32(b + 20, 0xFFFFFFF0u);
    CHECK(port_load_ptx(b, 28, out, 4) == -1);                  /* CLUT size wraps past the buffer */
    CHECK(port_load_ptx(b, 7, out, 4) == -1);
}

static void test_pack(void) {
    uint8_t p[64] = { 0 };
    PortPcm pcm;
    CHECK(port_pack_vag(p, 31, 0, &pcm) == -1);                 /* shorter than the offset table */
    put32(p, 64); put32(p + 4, 1);                              /* header starts at the end */
    CHECK(port_pack_vag(p, 64, 0, &pcm) == -1);
    put32(p, 32); put32(p + 4, 0x7FFFFFF0);                     /* header length wraps past the buffer */
    CHECK(port_pack_vag(p, 64, 0, &pcm) == -1);
    put32(p + 4, 32); put32(p + 8, 0x7FFFFFFF); put32(p + 12, 4);   /* body offset outside */
    CHECK(port_pack_vag(p, 64, 0, &pcm) == -1);
    CHECK(port_pack_vag(0, 64, 0, &pcm) == -1);
}

static void test_mc_dotdot(const char *save) {
    char p[700], old[256]; int r, fd;
    sceMcInit();
    sceMcGetInfo(0, 0, 0, 0, 0); mc(&r);
    sceMcMkdir(0, 0, "/DIR"); mc(&r); CHECK(r == 0);
    sceMcChdir(0, 0, "/DIR", old); mc(&r); CHECK(r == 0);
    fd = sceMcOpen(0, 0, "../../../../escape1.dat", 0x203); mc(&fd); CHECK(fd >= 0);
    if (fd >= 0) { sceMcWrite(fd, "x", 1); mc(&r); sceMcClose(fd); mc(&r); }
    fd = sceMcOpen(0, 0, "/../../DIR/../../escape2.dat", 0x203); mc(&fd); CHECK(fd >= 0);
    if (fd >= 0) { sceMcClose(fd); mc(&r); }
    sceMcChdir(0, 0, "../../..", old); mc(&r); CHECK(r == 0);   /* clamps to the card root */
    fd = sceMcOpen(0, 0, "escape3.dat", 0x203); mc(&fd); CHECK(fd >= 0);
    if (fd >= 0) { sceMcClose(fd); mc(&r); }
    for (int i = 1; i <= 3; i++) {
        snprintf(p, sizeof p, "%s/mc0/escape%d.dat", save, i); CHECK(exists(p));
        snprintf(p, sizeof p, "%s/escape%d.dat", save, i); CHECK(!exists(p));
        snprintf(p, sizeof p, "%s/../escape%d.dat", save, i); CHECK(!exists(p));
    }
}

int main(void) {
    char tmpl[] = "/tmp/portparseXXXXXX", save[600];
    char *dir = mkdtemp(tmpl);
    snprintf(save, sizeof save, "%s/save", dir);
    setenv("PORT_DISC_DIR", dir, 1);
    setenv("PORT_SAVE_DIR", save, 1);
    test_afs(dir);
    test_ptx();
    test_pack();
    test_mc_dotdot(save);
    printf(fails ? "%d FAILED\n" : "all parser tests passed\n", fails);
    return fails != 0;
}
