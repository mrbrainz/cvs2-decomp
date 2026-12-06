/* o32 side of standalone disctest PRX: verifies psp_disc_open, port_iso_find, port_disc_fopen,
 * and sceIo vs FILE* consistency on /SLUS_202.46 and /PS2/AFS00.AFS..AFS03.AFS. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_iso.h"
#include "port_os.h"
#include "psp_disc.h"
#include "psp_entry.h"

static int checks, fails;
#define CHECK(c) do { checks++; if (!(c)) { printf("[disctest] FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)

static void load_env(const char *game_dir) {
    char path[256], buf[1024];
    FILE *f;
    snprintf(path, sizeof path, "%s/env.txt", game_dir);
    f = fopen(path, "r");
    if (!f) return;
    while (fgets(buf, sizeof buf, f)) {
        char *eq, *end = buf + strlen(buf);
        while (end > buf && (end[-1] == '\n' || end[-1] == '\r')) *--end = 0;
        if (!buf[0] || buf[0] == '#') continue;
        eq = strchr(buf, '=');
        if (!eq) continue;
        *eq = 0;
        setenv(buf, eq + 1, 1);
    }
    fclose(f);
}

static uint32_t fnv32(const unsigned char *p, size_t n) {
    uint32_t h = 2166136261u;
    size_t i;
    for (i = 0; i < n; i++) {
        h ^= p[i];
        h *= 16777619u;
    }
    return h;
}

static void check_disc_file(const char *iso_path, const unsigned char *expect_prefix, size_t prefix_len) {
    uint32_t lsn = 0, sz = 0;
    int64_t base = -1, flen = -1;
    FILE *f;
    unsigned char *buf_fopen, *buf_sce;
    const char *img = port_disc_image();
    char full_iso[128];

    snprintf(full_iso, sizeof full_iso, "iso:/%s", iso_path[0] == '/' ? iso_path + 1 : iso_path);
    CHECK(port_iso_find(img, iso_path, &lsn, &sz) == 0 && sz > 0);
    f = port_disc_fopen(full_iso, &base, &flen);
    CHECK(f != NULL);
    CHECK(flen == (int64_t)sz);
    CHECK(base == (int64_t)psp_disc_base_offset() + (int64_t)lsn * PORT_ISO_SECTOR);
    if (!f || sz == 0 || sz > 262144u) {
        if (f) fclose(f);
        return;
    }

    buf_fopen = malloc(sz);
    buf_sce = malloc(sz);
    CHECK(buf_fopen != NULL && buf_sce != NULL);
    if (buf_fopen && buf_sce) {
        CHECK(port_fseek64(f, base, SEEK_SET) == 0);
        CHECK(fread(buf_fopen, 1, sz, f) == sz);
        CHECK(psp_disc_read_at((uint64_t)lsn * PORT_ISO_SECTOR, buf_sce, sz) == 0);
        CHECK(memcmp(buf_fopen, buf_sce, sz) == 0);
        if (prefix_len && sz >= prefix_len)
            CHECK(memcmp(buf_fopen, expect_prefix, prefix_len) == 0);
        printf("[disctest] %-18s lsn=%u size=%u fnv32=%08x\n",
               iso_path, (unsigned)lsn, (unsigned)sz, (unsigned)fnv32(buf_fopen, sz));
    }
    free(buf_fopen);
    free(buf_sce);
    fclose(f);
}

int disctest_run(void) {
    const char *gd = psp_game_dir();
    uint32_t lsn = 0, sz = 0;
    const char *img;

    printf("[disctest] start game_dir=%s eboot=%s\n",
           gd ? gd : "(null)", psp_eboot_path ? psp_eboot_path : "(null)");
    load_env(gd);

    CHECK(psp_disc_open() == 0);
    img = port_disc_image();
    CHECK(img != NULL && psp_disc_source_kind() != NULL);

    if (img) {
        static const unsigned char elf_magic[4] = { 0x7F, 'E', 'L', 'F' };
        static const unsigned char afs_magic[4] = { 'A', 'F', 'S', 0 };

        /* test_host_iso-style lookup checks */
        CHECK(port_iso_find(img, "slus_202.46;1", &lsn, &sz) == 0);
        CHECK(port_iso_find(img, "cdrom0:\\PS2\\AFS00.AFS;1", &lsn, &sz) == 0);
        CHECK(port_iso_find(img, "iso:/PS2/../PS2/./AFS01.AFS", &lsn, &sz) == 0);
        CHECK(port_iso_find(img, "PS2/AFS09.AFS", &lsn, &sz) == -1);
        CHECK(port_iso_find(img, "PS2", &lsn, &sz) == -1);
        CHECK(port_iso_find(img, "SLUS_202.46/X", &lsn, &sz) == -1);
        CHECK(port_iso_find(img, "", &lsn, &sz) == -1);
        CHECK(port_iso_find("ms0:/NONEXISTENT.ISO", "SLUS_202.46", &lsn, &sz) == -2);
        CHECK(port_disc_fopen("iso:/PS2/NOPE.AFS", NULL, NULL) == NULL);

        /* Read and compare /SLUS_202.46 and /PS2/AFS00..03.AFS */
        check_disc_file("/SLUS_202.46", elf_magic, 4);
        check_disc_file("/PS2/AFS00.AFS", afs_magic, 4);
        check_disc_file("/PS2/AFS01.AFS", afs_magic, 4);
        check_disc_file("/PS2/AFS02.AFS", afs_magic, 4);
        check_disc_file("/PS2/AFS03.AFS", afs_magic, 4);
    }

    psp_disc_report();
    psp_disc_close();
    printf("[disctest] %s (%d/%d checks)\n", fails == 0 ? "PASS" : "FAIL", checks - fails, checks);
    return fails == 0 ? 0 : 1;
}
