/* P97: port_iso_find / port_disc_fopen and the image-mode ADXF + ELF readers on a synthetic ISO 9660 image
   (no disc data). P206: port_disc_check refusals on synthetic images and folders, SHA-256 test vectors.
   PORT_REAL_ISO=<image> also checks the real disc layout (SLUS_202.46, PS2/AFS0n.AFS) and that the check accepts it
   as the Redump image. */
#include <sys/stat.h>
#ifndef _WIN32
#include <unistd.h>
#endif
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_iso.h"
#include "port_os.h"
#include "port_snd.h"
#include "port_host.h"

/* setenv is POSIX; MinGW/MSVC have _putenv_s (an empty value removes the variable there,
   which the shims treat the same as empty = unset). */
static void set_env(const char *name, const char *value) {
#ifdef _WIN32
    _putenv_s(name, value);
#else
    setenv(name, value, 1);
#endif
}

void *ADXF_OpenAfs(int ptid, int fid);
void *ADXF_Open(const char *fname, void *atr);
int ADXF_ReadNw(void *f, int nsct, void *buf);
int ADXF_GetFsizeSct(void *f);
int ADXF_Close(void *f);

static int fails;
#define CHECK(c) do { if (!(c)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)

#define SEC 2048
static unsigned char img[32 * SEC];

static void put32(unsigned char *p, uint32_t v) { p[0] = v; p[1] = v >> 8; p[2] = v >> 16; p[3] = v >> 24; }
static void put32be(unsigned char *p, uint32_t v) { p[0] = v >> 24; p[1] = v >> 16; p[2] = v >> 8; p[3] = v; }

/* One directory record at *at in sector `sec`; returns its length. Both-endian fields as ISO 9660 stores them. */
static int rec(int sec, int at, const char *name, int nlen, uint32_t lba, uint32_t size, int dir) {
    unsigned char *r = img + sec * SEC + at;
    int len = 33 + nlen + ((33 + nlen) & 1);
    memset(r, 0, len);
    r[0] = len;
    put32(r + 2, lba); put32be(r + 6, lba); put32(r + 10, size); put32be(r + 14, size);
    r[25] = dir ? 2 : 0;
    r[32] = nlen;
    memcpy(r + 33, name, nlen);
    return len;
}

static void build(const char *path) {
    FILE *f;
    int at, i;
    static const unsigned char elf_hdr[0x34] = { 0x7F, 'E', 'L', 'F', 1, 1, 1 };
    unsigned char *e;
    memset(img, 0, sizeof img);
    img[16 * SEC] = 1; memcpy(img + 16 * SEC + 1, "CD001", 5);
    rec(16, 156, "\0", 1, 18, SEC, 1);                     /* root at sector 18 */
    img[17 * SEC] = 0xFF; memcpy(img + 17 * SEC + 1, "CD001", 5);
    at = rec(18, 0, "\0", 1, 18, SEC, 1);                  /* "." */
    at += rec(18, at, "\1", 1, 18, SEC, 1);                /* ".." */
    at += rec(18, at, "PS2", 3, 19, 2 * SEC, 1);
    at += rec(18, at, "SLUS_202.46;1", 13, 22, 0x64, 0);
    /* PS2 directory spans two sectors (records do not cross; the second sector holds AFS01). */
    at = rec(19, 0, "\0", 1, 19, 2 * SEC, 1);
    at += rec(19, at, "\1", 1, 18, SEC, 1);
    at += rec(19, at, "AFS00.AFS;1", 11, 24, 3000, 0);
    rec(20, 0, "AFS01.AFS;1", 11, 26, 16, 0);
    /* SLUS_202.46: ELF header + one PT_LOAD (offset 0x54, vaddr 0x100000, 16 bytes) */
    e = img + 22 * SEC;
    memcpy(e, elf_hdr, sizeof elf_hdr);
    put32(e + 0x1C, 0x34); e[0x2A] = 0x20; e[0x2C] = 1;
    put32(e + 0x34, 1); put32(e + 0x38, 0x54); put32(e + 0x3C, 0x100000); put32(e + 0x44, 16);
    memcpy(e + 0x54, "0123456789abcdef", 16);
    /* AFS00: "AFS\0", 2 entries: (0x20, 2100) and (0x900, 10); entry 0 = 'A'.., entry 1 = "entry one!" */
    e = img + 24 * SEC;
    memcpy(e, "AFS\0", 4); put32(e + 4, 2); put32(e + 8, 0x20); put32(e + 12, 2100); put32(e + 16, 0x900); put32(e + 20, 10);
    for (i = 0; i < 2100; i++) e[0x20 + i] = (unsigned char)('A' + i % 26);
    memcpy(e + 0x900, "entry one!", 10);
    memcpy(img + 26 * SEC, "AFS01 contents..", 16);
    f = fopen(path, "wb");
    fwrite(img, 1, sizeof img, f);
    fclose(f);
}

static void write_file(const char *path, const void *data, size_t n) {
    FILE *f = fopen(path, "wb");
    if (f) { fwrite(data, 1, n, f); fclose(f); }
}

/* P206: the disc check's refusals (the synthetic SLUS_202.46 is not the retail executable) */
static void disc_checks(const char *path) {
    char msg[1024], hex[65], p[600], q[700];
    static const unsigned char zeros[40 * SEC];
    int i;
    port_sha256_hex("abc", 3, hex);
    CHECK(!strcmp(hex, "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"));
    port_sha256_hex("", 0, hex);
    CHECK(!strcmp(hex, "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"));
    port_sha256_hex("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq", 56, hex);   /* two padding blocks */
    CHECK(!strcmp(hex, "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1"));
    snprintf(p, sizeof p, "%s.zero", path);
    write_file(p, zeros, sizeof zeros);
    CHECK(port_disc_check(p, msg, sizeof msg) == -1 && strstr(msg, "not a disc image"));
    remove(p);
    CHECK(port_disc_check(path, msg, sizeof msg) == -1 && strstr(msg, "has no PS2/AFS02.AFS"));   /* AFS00, AFS01 only */
    rec(20, 44, "AFS02.AFS;1", 11, 26, 16, 0);
    rec(20, 88, "AFS03.AFS;1", 11, 26, 16, 0);
    snprintf(p, sizeof p, "%s.full", path);
    write_file(p, img, sizeof img);
    CHECK(port_disc_check(p, msg, sizeof msg) == -1 && strstr(msg, "is not the retail SLUS-20246 executable"));
    remove(p);
    memset(img + 16 * SEC, 0, SEC); memcpy(img + 16 * SEC + 1, "CD001", 5); img[16 * SEC] = 1;   /* root without SLUS_202.46 */
    rec(16, 156, "\0", 1, 19, 2 * SEC, 1);                                                     /* root = the PS2 dir */
    snprintf(p, sizeof p, "%s.other", path);
    write_file(p, img, sizeof img);
    CHECK(port_disc_check(p, msg, sizeof msg) == -1 && strstr(msg, "has no SLUS_202.46"));
    remove(p);
    /* folders */
    snprintf(p, sizeof p, "%s.dir", path);
    port_mkdir(p);
    CHECK(port_disc_check(p, msg, sizeof msg) == -1 && strstr(msg, "has no PS2 folder"));
    snprintf(q, sizeof q, "%s/PS2", p); port_mkdir(q);
    CHECK(port_disc_check(p, msg, sizeof msg) == -1 && strstr(msg, "has no SLUS_202.46"));
    snprintf(q, sizeof q, "%s/SLUS_202.46", p); write_file(q, "not the game", 12);
    CHECK(port_disc_check(p, msg, sizeof msg) == -1 && strstr(msg, "has no PS2/AFS00.AFS"));
    for (i = 0; i < 4; i++) { snprintf(q, sizeof q, "%s/PS2/AFS0%d.AFS", p, i); write_file(q, "AFS", 4); }
    CHECK(port_disc_check(p, msg, sizeof msg) == -1 && strstr(msg, "is not the retail SLUS-20246 executable"));
    for (i = 0; i < 4; i++) { snprintf(q, sizeof q, "%s/PS2/AFS0%d.AFS", p, i); remove(q); }
    snprintf(q, sizeof q, "%s/SLUS_202.46", p); remove(q);
    snprintf(q, sizeof q, "%s/PS2", p); rmdir(q);
    rmdir(p);
}

static void real_disc(const char *iso) {
    uint32_t lsn, size;
    static const char *names[] = { "SLUS_202.46", "SYSTEM.CNF", "PS2/AFS00.AFS", "PS2/AFS01.AFS", "PS2/AFS02.AFS",
                                   "PS2/AFS03.AFS", "PS2/0FLIST.DIR", "MODULES/LIBSD.IRX" };
    unsigned i;
    for (i = 0; i < sizeof names / sizeof *names; i++) {
        int r = port_iso_find(iso, names[i], &lsn, &size);
        CHECK(r == 0);
        if (!r) printf("  %-18s lsn 0x%06x size %u\n", names[i], lsn, size);
    }
    CHECK(port_iso_find(iso, "\\PS2\\AFS02.AFS;1", &lsn, &size) == 0 && size == 95610880u);
    CHECK(port_iso_find(iso, "SLUS_202.46", &lsn, &size) == 0 && size == 4854308u);
    {
        char msg[1024];
        CHECK(port_disc_check(iso, msg, sizeof msg) == 0);
        CHECK(port_disc_identify(iso, msg, sizeof msg) == 1);
        printf("  disc check: %s\n", msg);
    }
}

int main(void) {
    char path[512];
    uint32_t lsn = 0, size = 0;
    int64_t base, len;
    unsigned char buf[3 * SEC], out[8];
    FILE *f;
    void *a;
    snprintf(path, sizeof path, "test_host_iso.tmp.iso");  /* current directory, removed at the end */
    build(path);

    CHECK(port_iso_find(path, "SLUS_202.46", &lsn, &size) == 0 && lsn == 22 && size == 0x64);
    CHECK(port_iso_find(path, "slus_202.46;1", &lsn, &size) == 0 && lsn == 22);
    CHECK(port_iso_find(path, "cdrom0:\\PS2\\AFS00.AFS;1", &lsn, &size) == 0 && lsn == 24 && size == 3000);
    CHECK(port_iso_find(path, "iso:/PS2/../PS2/./AFS01.AFS", &lsn, &size) == 0 && lsn == 26 && size == 16);  /* 2nd dir sector */
    CHECK(port_iso_find(path, "PS2/AFS09.AFS", &lsn, &size) == -1);
    CHECK(port_iso_find(path, "PS2", &lsn, &size) == -1);                /* a directory is not a file */
    CHECK(port_iso_find(path, "SLUS_202.46/X", &lsn, &size) == -1);      /* a file is not a directory */
    CHECK(port_iso_find(path, "", &lsn, &size) == -1);
    CHECK(port_iso_find("/nonexistent/x.iso", "SLUS_202.46", &lsn, &size) == -2);
    {   /* not an ISO: no CD001 at sector 16 */
        char bad[520]; snprintf(bad, sizeof bad, "%s.bad", path);
        f = fopen(bad, "wb"); fwrite(img, 1, 17 * SEC - 1, f); fclose(f);
        CHECK(port_iso_find(bad, "SLUS_202.46", &lsn, &size) == -2);
        remove(bad);
    }

    set_env("PORT_DISC_IMAGE", path);
    set_env("PORT_DISC_DIR", ""); set_env("PORT_ELF", "");  /* empty = unset */
    CHECK(port_disc_image() && !strcmp(port_disc_image(), path));
    CHECK((f = port_disc_fopen("iso:/PS2/AFS01.AFS", &base, &len)) != 0 && base == 26 * SEC && len == 16);
    if (f) { CHECK(fseek(f, (long)base, SEEK_SET) == 0 && fread(buf, 1, 16, f) == 16 && !memcmp(buf, "AFS01 contents..", 16)); fclose(f); }
    CHECK(port_disc_fopen("iso:/PS2/NOPE", &base, &len) == 0);

    /* ADXF over the image: default partition 0 = iso:/PS2/AFS00.AFS */
    CHECK((a = ADXF_OpenAfs(0, 0)) != 0);
    if (a) {
        CHECK(ADXF_GetFsizeSct(a) == 2);
        memset(buf, 0, sizeof buf);
        CHECK(ADXF_ReadNw(a, 2, buf) == 2);
        CHECK(buf[0] == 'A' && buf[25] == 'Z' && buf[2099] == (unsigned char)('A' + 2099 % 26) && buf[2100] == 0);
        ADXF_Close(a);
    }
    CHECK((a = ADXF_OpenAfs(0, 1)) != 0);
    if (a) { CHECK(ADXF_ReadNw(a, 1, buf) == 1 && !memcmp(buf, "entry one!", 10)); ADXF_Close(a); }
    CHECK(ADXF_OpenAfs(0, 2) == 0);   /* fid out of range */
    CHECK((a = ADXF_Open("cdrom0:\\AFS01.AFS;1", 0)) != 0);  /* map_path: relative to the disc dir iso:/PS2 */
    if (a) { CHECK(ADXF_ReadNw(a, 1, buf) == 1 && !memcmp(buf, "AFS01 contents..", 16)); ADXF_Close(a); }

    /* ELF tables: default $PORT_DISC_DIR/../SLUS_202.46 = iso:/PS2/../SLUS_202.46 */
    CHECK(port_elf_read(0x100004, out, 4) == 0 && !memcmp(out, "4567", 4));
    CHECK(port_elf_read(0x10000E, out, 4) != 0);  /* past the segment */
    set_env("PORT_ELF", "iso:/SLUS_202.46");
    CHECK(port_elf_read(0x100000, out, 2) == 0 && !memcmp(out, "01", 2));
    set_env("PORT_ELF", "");
    disc_checks(path);
    remove(path);

    set_env("PORT_DISC_IMAGE", "");
    CHECK(!strcmp(port_disc_dir(), "disc/PS2"));
    if (getenv("PORT_REAL_ISO")) real_disc(getenv("PORT_REAL_ISO"));
    if (fails) { fprintf(stderr, "test_host_iso: %d failures\n", fails); return 1; }
    printf("test_host_iso: OK\n");
    return 0;
}
