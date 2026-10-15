/* Host unit tests for the real shims: AFS reads via ADXF, memory-card save round-trip, pad buffer. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "port_host.h"

void *ADXF_OpenAfs(int, int); void *ADXF_Open(const char *, void *);
int ADXF_ReadNw(void *, int, void *); int ADXF_GetStat(void *); int ADXF_GetFsizeSct(void *); int ADXF_Close(void *);
int ADXF_LoadPartitionNw(int, const char *, void *, void *);
int sceMcInit(void); int sceMcSync(int, int *, int *); int sceMcGetInfo(int, int, int *, int *, int *);
int sceMcMkdir(int, int, const char *); int sceMcChdir(int, int, const char *, char *);
int sceMcOpen(int, int, const char *, int); int sceMcWrite(int, const void *, int); int sceMcRead(int, void *, int);
int sceMcSeek(int, int, int); int sceMcClose(int); int sceMcDelete(int, int, const char *);
int sceMcGetDir(int, int, const char *, unsigned, int, void *);
int scePadRead(int, int, unsigned char *); int sceCdReadClock(unsigned char *);
int sceOpen(const char *, int); int sceWrite(int, const void *, int); int sceLseek(int, int, int); int sceClose(int);
#include <stdint.h>
int flFileWrite(const char *, const void *, int);
typedef struct { uintptr_t ptr; int index; } Frame;
void *flAllocMemory(int); void *flAllocMemoryS(int); int flGetFrame(Frame *); void flReleaseFrame(Frame *);
int flPS2GetSystemMemoryHandle(int, int); void *flPS2GetSystemBuffAdrs(int); int flPS2ReleaseSystemMemory(int);
void flPS2SystemTmpBuffInit(void); void flPS2SystemTmpBuffFlush(void); void *flPS2GetSystemTmpBuff(int, int); int flFileAppend(const char *, const void *, int);

static int fails;
#define CHECK(c) do { if (!(c)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)

static void put32(FILE *f, unsigned v) { unsigned char b[4] = { v, v >> 8, v >> 16, v >> 24 }; fwrite(b, 1, 4, f); }

static int mc(int *res) { int cmd; return sceMcSync(0, &cmd, res); }

static void test_afs(const char *dir) {
    char path[512]; FILE *f; unsigned char buf[4096]; void *h; int i;
    /* AFS07.AFS: entry 0 = 100 bytes of 'A', entry 1 = 3000 bytes counting, data at 0x800 / 0x1000 */
    snprintf(path, sizeof path, "%s/AFS07.AFS", dir);
    f = fopen(path, "wb");
    fwrite("AFS\0", 1, 4, f); put32(f, 2); put32(f, 0x800); put32(f, 100); put32(f, 0x1000); put32(f, 3000);
    fseek(f, 0x800, SEEK_SET); for (i = 0; i < 100; i++) fputc('A', f);
    fseek(f, 0x1000, SEEK_SET); for (i = 0; i < 3000; i++) fputc(i & 0xFF, f);
    fclose(f);

    h = ADXF_OpenAfs(7, 1);
    CHECK(h != 0);
    CHECK(ADXF_GetFsizeSct(h) == 2);
    CHECK(ADXF_ReadNw(h, 2, buf) == 2);
    CHECK(ADXF_GetStat(h) == 3);
    for (i = 0; i < 3000; i++) if (buf[i] != (i & 0xFF)) break;
    CHECK(i == 3000);
    CHECK(buf[3000] == 0 && buf[4095] == 0);
    ADXF_Close(h);

    h = ADXF_OpenAfs(7, 0);
    CHECK(h && ADXF_ReadNw(h, 1, buf) == 1 && buf[0] == 'A' && buf[99] == 'A' && buf[100] == 0);
    ADXF_Close(h);
    CHECK(ADXF_OpenAfs(7, 2) == 0); /* out of range */

    /* partition rebinding to a named file, and plain ADXF_Open with a cdrom path */
    CHECK(ADXF_LoadPartitionNw(3, "cdrom0:\\AFS07.AFS;1", 0, 0) == 0);
    h = ADXF_OpenAfs(3, 0); CHECK(h != 0); ADXF_Close(h);
    h = ADXF_Open("\\AFS07.AFS", 0); CHECK(h && ADXF_GetFsizeSct(h) == 4); ADXF_Close(h);
}

/* Cross-check against the real disc when present: AFS01 entry 0 vs a raw read of its table. */
static void test_real_disc(void) {
    char path[512]; FILE *f; unsigned char hdr[16], *a, *b; void *h; unsigned off, size, n;
    const char *d = getenv("PORT_REAL_DISC");
    if (!d) return;
    snprintf(path, sizeof path, "%s/AFS01.AFS", d);
    if (!(f = fopen(path, "rb"))) { printf("skip real disc (%s)\n", path); return; }
    fread(hdr, 1, 16, f);
    off = hdr[8] | hdr[9] << 8 | hdr[10] << 16 | (unsigned)hdr[11] << 24;
    size = hdr[12] | hdr[13] << 8 | hdr[14] << 16 | (unsigned)hdr[15] << 24;
    n = (size + 2047) / 2048;
    a = calloc(n, 2048); b = calloc(n, 2048);
    fseek(f, off, SEEK_SET); fread(a, 1, size, f); fclose(f);
    setenv("PORT_DISC_DIR", d, 1);
    h = ADXF_OpenAfs(1, 0);
    CHECK(h && ADXF_ReadNw(h, n, b) == (int)n && !memcmp(a, b, size));
    ADXF_Close(h);
    printf("real disc AFS01[0]: %u bytes ok\n", size);
    free(a); free(b);
}

static void test_mc(void) {
    char data[300], back[300], old[256]; int r, fd, i;
    unsigned char tbl[4][64];
    for (i = 0; i < 300; i++) data[i] = (char)(i * 7);
    sceMcInit();
    CHECK(mc(&r) == -1); /* idle */
    sceMcGetInfo(0, 0, 0, 0, 0); CHECK(mc(&r) == 1 && r == 0);
    sceMcMkdir(0, 0, "/BASLUS-20246CVS2"); mc(&r); CHECK(r == 0);
    sceMcChdir(0, 0, "/BASLUS-20246CVS2", old); mc(&r); CHECK(r == 0 && !strcmp(old, "/"));
    fd = sceMcOpen(0, 0, "SAVE.DAT", 0x203), mc(&fd); CHECK(fd >= 0);
    sceMcWrite(fd, data, 300); mc(&r); CHECK(r == 300);
    sceMcClose(fd); mc(&r); CHECK(r == 0);

    sceMcChdir(0, 0, "/", 0); mc(&r);
    sceMcOpen(0, 0, "BASLUS-20246CVS2/SAVE.DAT", 1); mc(&fd); CHECK(fd >= 0);
    sceMcSeek(fd, 0, 2); mc(&r); CHECK(r == 300);
    sceMcSeek(fd, 0, 0); mc(&r);
    sceMcRead(fd, back, 300); mc(&r); CHECK(r == 300 && !memcmp(data, back, 300));
    sceMcClose(fd); mc(&r);

    sceMcGetDir(0, 0, "/BASLUS-20246CVS2/*", 0, 4, tbl); mc(&r); CHECK(r == 1);
    CHECK(!strcmp((char *)tbl[0] + 32, "SAVE.DAT") && tbl[0][16] == 44 && tbl[0][17] == 1);

    sceMcDelete(0, 0, "/BASLUS-20246CVS2/SAVE.DAT"); mc(&r); CHECK(r == 0);
    sceMcOpen(0, 0, "/BASLUS-20246CVS2/SAVE.DAT", 1); mc(&r); CHECK(r < 0);
}

static void test_fileio_pad_clock(const char *dir) {
    char path[512], back[8]; unsigned char pad[32], clk[8]; int fd; FILE *f;
    snprintf(path, sizeof path, "host0:%s/log.txt", dir);
    fd = sceOpen(path, 0x602); CHECK(fd >= 0);
    CHECK(sceWrite(fd, "hello", 5) == 5 && sceLseek(fd, 0, 1) == 5);
    sceClose(fd);
    snprintf(path, sizeof path, "%s/log.txt", dir);
    f = fopen(path, "rb"); CHECK(f && fread(back, 1, 5, f) == 5 && !memcmp(back, "hello", 5)); if (f) fclose(f);

    port_pad_set_keys(0, 0x4010); /* CROSS | UP */
    port_pad_poll();
    CHECK(scePadRead(0, 0, pad) == 32 && pad[1] == 0x79);
    CHECK(pad[2] == (unsigned char)~0x10 && pad[3] == (unsigned char)~0x40);
    CHECK(pad[8 + 2] == 0xFF && pad[8 + 6] == 0xFF && pad[8 + 0] == 0);

    CHECK(sceCdReadClock(clk) == 1 && (clk[6] >> 4) <= 1 && (clk[6] & 0xF) <= 9);
}

/* flFileWrite/flFileAppend: "cdrom0:" + upper-cased name + ";1" under the disc dir. */
static void test_flfile(const char *dir) {
    char path[512], back[16]; FILE *f;
    CHECK(flFileWrite("dump.bin", "abc", 3) == 1);
    CHECK(flFileAppend("Dump.Bin", "de", 2) == 1);
    CHECK(flFileWrite("dump.bin", "XY", 2) == 1 && flFileAppend("dump.bin", "Z", 1) == 1); /* write truncates */
    snprintf(path, sizeof path, "%s/DUMP.BIN", dir);
    f = fopen(path, "rb");
    CHECK(f && fread(back, 1, sizeof back, f) == 3 && !memcmp(back, "XYZ", 3)); if (f) fclose(f);
    CHECK(flFileAppend("missing.bin", "q", 1) == 0); /* append does not create */
    CHECK(flFileWrite("nodir/x.bin", "q", 1) == 0);
}

static void test_mem(void) {
    Frame fr; char *a, *b, *c, *t, *u, *v; int h, h2, i;
    port_mem_init(0x1000);
    a = flAllocMemory(1);
    CHECK(a && ((uintptr_t)a & 0x3F) == 0);
    b = flAllocMemory(0x41);                  /* rounds to 0x80 */
    CHECK(b == a + 0x40);
    CHECK(flGetFrame(&fr) == 1 && fr.ptr == (uintptr_t)(b + 0x80) && fr.index == 0);
    c = flAllocMemory(0x100); CHECK(c == b + 0x80);
    t = flAllocMemoryS(0x10);                 /* top end, aligned */
    CHECK(t == a + 0x1000 - 0x40);
    flReleaseFrame(&fr);
    CHECK(flAllocMemory(0x10) == c);          /* bottom rewound, top kept */
    CHECK(flAllocMemory(0x1000) == 0);        /* no room */
    CHECK(flAllocMemoryS(0x40) == t - 0x40);

    h = flPS2GetSystemMemoryHandle(100, 1); h2 = flPS2GetSystemMemoryHandle(200, 1);
    CHECK(h > 0 && h2 > 0 && h != h2 && flPS2GetSystemBuffAdrs(h) && flPS2GetSystemBuffAdrs(h) != flPS2GetSystemBuffAdrs(h2));
    CHECK(flPS2ReleaseSystemMemory(h) == 1 && flPS2GetSystemBuffAdrs(h) == 0 && flPS2ReleaseSystemMemory(h) == 0);
    flPS2ReleaseSystemMemory(h2);

    flPS2SystemTmpBuffInit();
    u = flPS2GetSystemTmpBuff(3, 1);
    v = flPS2GetSystemTmpBuff(16, 16);
    CHECK(((uintptr_t)v & 15) == 0 && v >= u + 3 && v < u + 3 + 16);
    for (i = 0; i < 7; i++) flPS2GetSystemTmpBuff(0x10000, 16);   /* fill most of 512 KB */
    flPS2SystemTmpBuffFlush();
    CHECK(flPS2GetSystemTmpBuff(3, 1) == u); /* rewound */
    port_tmpbuff_select(1); flPS2SystemTmpBuffFlush();
    t = flPS2GetSystemTmpBuff(0x80000, 1);   /* exactly fits the other buffer */
    CHECK(t && t != u);
    port_tmpbuff_select(0); flPS2SystemTmpBuffFlush();
    CHECK(flPS2GetSystemTmpBuff(1, 1) == u);
}

int main(void) {
    char tmpl[] = "/tmp/porttestXXXXXX", save[600];
    char *dir = mkdtemp(tmpl);
    snprintf(save, sizeof save, "%s/save", dir);
    setenv("PORT_DISC_DIR", dir, 1);
    setenv("PORT_SAVE_DIR", save, 1);
    test_afs(dir);
    test_mc();
    test_fileio_pad_clock(dir);
    test_flfile(dir);
    test_mem();
    test_real_disc();
    printf(fails ? "%d FAILED\n" : "all host I/O tests passed\n", fails);
    return fails != 0;
}
