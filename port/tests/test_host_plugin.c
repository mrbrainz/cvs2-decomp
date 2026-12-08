/* Unit tests for Plugin system, VFS overlay, and HLE overrides (P26). */

#include "port_plugin.h"
#include "port_gameplay.h"
#include "port_rules.h"
#include "port_hal.h"
#include "port_host.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <sys/stat.h>
#include <unistd.h>
#include "test_compat.h"

/* Forward declare sceOpen / sceClose from shims/host_file.c */
int sceOpen(const char *name, int flags);
int sceClose(int fd);
int flMISCGetMicroSecond(void);
int flMISCGetTimeOfDay(int *tv);
void *ADXF_OpenAfs(int ptid, int fid);
int ADXF_ReadNw(void *f, int nsct, void *buf);
int ADXF_GetFsizeSct(void *f);
int ADXF_Close(void *f);

static void put(const char *path, const void *data, size_t n) {
    FILE *f = fopen(path, "wb");
    assert(f);
    assert(fwrite(data, 1, n, f) == n);
    fclose(f);
}
static void put_s(const char *path, const char *text) { put(path, text, strlen(text)); }

static void le32(unsigned char *b, unsigned v) { b[0] = v; b[1] = v >> 8; b[2] = v >> 16; b[3] = v >> 24; }

/* AFS entry fid read through ADXF_OpenAfs into buf (one sector); returns its size in sectors or -1. */
static int afs_read(int ptid, int fid, char *buf) {
    void *f = ADXF_OpenAfs(ptid, fid);
    int n;
    if (!f) return -1;
    memset(buf, 0, 2048);
    n = ADXF_GetFsizeSct(f);
    ADXF_ReadNw(f, 1, buf);
    ADXF_Close(f);
    return n;
}

/* P147: gameplay plugin loading, AFS entry overlay and data patches (port_gameplay.h). */
static void test_gameplay(void) {
    static const char *dirs[] = { "test_gp", "test_gp/save", "test_gp/save/plugins", "test_gp/save/plugins/cvs2-pro",
                                  "test_gp/save/plugins/cvs2-pro/afs02", "test_gp/save/plugins/zz-other", "test_gp/disc" };
    unsigned char afs[0x3000] = {0}, pat[40] = {0};
    unsigned char mem[16];
    char buf[2048];
    size_t i;
    for (i = 0; i < sizeof dirs / sizeof *dirs; i++) mkdir(dirs[i], 0755);
    /* disc AFS02: 9 entries; 7 and 8 hold "VANILLA7" / "VANILLA8" */
    memcpy(afs, "AFS", 4); le32(afs + 4, 9);
    le32(afs + 8 + 8 * 7, 0x1000); le32(afs + 12 + 8 * 7, 8); memcpy(afs + 0x1000, "VANILLA7", 8);
    le32(afs + 8 + 8 * 8, 0x2000); le32(afs + 12 + 8 * 8, 8); memcpy(afs + 0x2000, "VANILLA8", 8);
    put("test_gp/disc/AFS02.AFS", afs, sizeof afs);
    put_s("test_gp/save/plugins/cvs2-pro/afs02/7.bin", "PRO-ENTRY-7");
    /* data patches: 0x1002 "abc", 0x100F "z" */
    memcpy(pat, "CVS2DP\1\0", 8); le32(pat + 8, 2);
    le32(pat + 12, 0x1002); le32(pat + 16, 3); memcpy(pat + 20, "abc", 3);
    le32(pat + 24, 0x100F); le32(pat + 28, 1); pat[32] = 'z';
    put("test_gp/save/plugins/cvs2-pro/data_patches.bin", pat, 36);
    put_s("test_gp/save/plugins/cvs2-pro/plugin.json",
          "{\"format\": 1, \"game\": \"SLUS-20246\", \"id\": \"cvs2-pro\", \"name\": \"PRO \\\"test\\\"\",\n"
          " \"version\": \"1.0\", \"kind\": \"gameplay\", \"min_engine\": 1,\n"
          " \"gameplay\": {\"afs\": [{\"archive\": 2, \"dir\": \"afs02\", \"entries\": [7]}],\n"
          "              \"data_patches\": \"data_patches.bin\"}}\n");
    put_s("test_gp/save/plugins/zz-other/plugin.json",
          "{\"format\": 1, \"game\": \"SLUS-20246\", \"id\": \"zz-other\", \"name\": \"x\", \"version\": \"1\",\n"
          " \"kind\": \"gameplay\", \"gameplay\": {}}");
    setenv("PORT_DISC_DIR", "test_gp/disc", 1);
    port_vfs_clear();

    /* nothing enabled: vanilla */
    put_s("test_gp/save/plugins.json", "{\"format\": 1, \"enabled\": []}");
    assert(port_gameplay_load("test_gp/save", NULL) == 0);
    assert(!*port_gameplay_rules() && port_gameplay_patch_count() == 0);
    assert(afs_read(2, 7, buf) == 1 && !memcmp(buf, "VANILLA7", 8));

    /* enabled (with a render plugin id that is not installed here, and a second gameplay plugin) */
    put_s("test_gp/save/plugins.json", "{\"format\": 1, \"enabled\": [\"zz-other\", \"cvs2-4k-upscale\", \"cvs2-pro\"]}");
    assert(port_gameplay_load("test_gp/save", NULL) == 1);
    assert(!strcmp(port_gameplay_id(), "cvs2-pro") && !*port_gameplay_rules());
    assert(afs_read(2, 7, buf) == 1 && !strcmp(buf, "PRO-ENTRY-7"));
    assert(afs_read(2, 8, buf) == 1 && !memcmp(buf, "VANILLA8", 8));
    assert(afs_read(1, 7, buf) < 0);  /* other archives untouched (no AFS01 on this disc) */
    assert(port_gameplay_patch_count() == 2);
    assert(port_gameplay_patch(0)->addr == 0x1002 && port_gameplay_patch(0)->len == 3);
    memset(mem, '.', sizeof mem);
    assert(port_gameplay_apply_patches(mem, 0x1000, sizeof mem) == 2);
    assert(!memcmp(mem, "..abc..........z", 16));
    assert(port_gameplay_apply_patches(mem, 0x1004, sizeof mem) == -1);  /* 0x1002 outside: nothing written */

    /* refused: rules that are not a .wasm module (the P184 built-in "pro"), a rule module on this 64-bit build
       (wasm32 port only, P188), and a broken patch file */
    put_s("test_gp/save/plugins.json", "{\"format\": 1, \"enabled\": [\"zz-other\"]}");
    put_s("test_gp/save/plugins/zz-other/plugin.json",
          "{\"format\": 1, \"game\": \"SLUS-20246\", \"id\": \"zz-other\", \"name\": \"x\", \"version\": \"1\",\n"
          " \"kind\": \"gameplay\", \"gameplay\": {\"rules\": \"pro\"}}");
    assert(port_gameplay_load("test_gp/save", NULL) == 0 && !*port_gameplay_rules());
    put_s("test_gp/save/plugins/zz-other/plugin.json",
          "{\"format\": 1, \"game\": \"SLUS-20246\", \"id\": \"zz-other\", \"name\": \"x\", \"version\": \"1\",\n"
          " \"kind\": \"gameplay\", \"min_engine\": 2, \"gameplay\": {\"rules\": \"rules.wasm\"}}");
    put_s("test_gp/save/plugins/zz-other/rules.wasm", "not wasm");
    assert(port_gameplay_load("test_gp/save", NULL) == 0 && !*port_gameplay_rules() && !port_rules_hooks());
    unlink("test_gp/save/plugins/zz-other/rules.wasm");
    put_s("test_gp/save/plugins.json", "{\"format\": 1, \"enabled\": [\"cvs2-pro\"]}");
    put("test_gp/save/plugins/cvs2-pro/data_patches.bin", pat, 35);
    assert(port_gameplay_load("test_gp/save", NULL) == 0);
    assert(afs_read(2, 7, buf) == 1 && !memcmp(buf, "VANILLA7", 8));

    port_gameplay_reset();
    unlink("test_gp/save/plugins/cvs2-pro/afs02/7.bin");
    unlink("test_gp/save/plugins/cvs2-pro/data_patches.bin");
    unlink("test_gp/save/plugins/cvs2-pro/plugin.json");
    unlink("test_gp/save/plugins/zz-other/plugin.json");
    unlink("test_gp/save/plugins.json");
    unlink("test_gp/disc/AFS02.AFS");
    for (i = sizeof dirs / sizeof *dirs; i-- > 0;) rmdir(dirs[i]);
    rmdir("test_gp/save/plugins/cvs2-pro/afs02");
}

static bool s_frame_begin_called = false;
static bool s_frame_end_called = false;
static uint64_t s_last_frame = 0;

static void test_frame_begin_cb(void *user_data, uint64_t frame_num) {
    (void)user_data;
    s_frame_begin_called = true;
    s_last_frame = frame_num;
}

static void test_frame_end_cb(void *user_data, uint64_t frame_num) {
    (void)user_data;
    s_frame_end_called = true;
    s_last_frame = frame_num;
}

static bool s_tex_upload_hook_called = false;
static bool test_tex_upload_cb(void *user_data, uint32_t hash, int w, int h, const void *src, void **out_replacement) {
    (void)user_data;
    (void)hash;
    (void)w;
    (void)h;
    (void)src;
    s_tex_upload_hook_called = true;
    static uint32_t dummy_pixels[16] = { 0xFF00FF00 };
    *out_replacement = dummy_pixels;
    return true;
}

static uint32_t test_input_hook_cb(void *user_data, int port, uint32_t buttons) {
    (void)user_data;
    if (port == 0) {
        /* Inject START button (0x8) */
        return buttons | 0x8;
    }
    return buttons;
}

static bool test_plugin_init(const PortPluginAPI *papi) {
    papi->register_hook(PORT_HOOK_FRAME_BEGIN, (void *)test_frame_begin_cb, NULL, 0);
    papi->register_hook(PORT_HOOK_FRAME_END, (void *)test_frame_end_cb, NULL, 0);
    papi->register_hook(PORT_HOOK_TEX_UPLOAD, (void *)test_tex_upload_cb, NULL, 0);
    papi->register_hook(PORT_HOOK_INPUT, (void *)test_input_hook_cb, NULL, 0);
    return true;
}

static int custom_microsecond_fn(void) {
    return 12345678;
}

int main(void) {
    printf("Starting test_host_plugin...\n");

    /* 1. System initialization and Built-in Scale plugin test */
    assert(port_plugin_system_init());
    assert(port_plugin_scale_get() == 1.0f);

    /* Test 2x and 4x scale */
    port_plugin_scale_set(2.0f);
    assert(port_plugin_scale_get() == 2.0f);
    assert(port_plugin_dispatch_render_scale(1.0f) == 2.0f);

    port_plugin_scale_set(4.0f);
    assert(port_plugin_scale_get() == 4.0f);
    assert(port_plugin_dispatch_render_scale(1.0f) == 4.0f);

    /* 2. Hook registration and frame boundary dispatch */
    const PortPluginAPI *api = NULL;
    /* Register custom hooks directly */
    port_plugin_dispatch_frame_begin(42);
    assert(!s_frame_begin_called);

    /* Emulate a plugin registering hooks */
    static struct {
        int dummy;
    } s_dummy;
    (void)s_dummy;
    PortPluginInfo custom_info;
    memset(&custom_info, 0, sizeof(custom_info));
    snprintf(custom_info.name, sizeof(custom_info.name), "test_hooks_plugin");
    snprintf(custom_info.version, sizeof(custom_info.version), "1.0.0");
    custom_info.api_version = PORT_PLUGIN_API_VERSION;
    assert(port_plugin_register_builtin(&custom_info, test_plugin_init, NULL));

    port_plugin_dispatch_frame_begin(100);
    assert(s_frame_begin_called);
    assert(s_last_frame == 100);

    port_plugin_dispatch_frame_end(100);
    assert(s_frame_end_called);

    /* 3. Texture replacement hook test */
    void *replacement = NULL;
    uint32_t dummy_src = 0x1234;
    bool replaced = port_plugin_dispatch_tex_upload(0xABCDEF, 64, 64, &dummy_src, &replacement);
    assert(replaced);
    assert(s_tex_upload_hook_called);
    assert(replacement != NULL);

    /* 4. Input modifier hook test */
    port_pad_set_keys(0, 0x1); /* SELECT */
    port_pad_poll();
    unsigned buttons = port_pad_buttons(0);
    /* Should have SELECT (0x1) and injected START (0x8) */
    assert((buttons & 0x1) != 0);
    assert((buttons & 0x8) != 0);

    /* 5. HLE Function Override test */
    assert(flMISCGetMicroSecond() != 12345678);
    port_hle_set_override("flMISCGetMicroSecond", 0x134B38, (void *)custom_microsecond_fn);
    assert(flMISCGetMicroSecond() == 12345678);
    {   /* P223: retail 0x34CAC0 stores the microsecond word in both words and returns 0 */
        int tv[3] = { -1, -1, -1 };
        assert(flMISCGetTimeOfDay(tv) == 0 && tv[0] == 12345678 && tv[1] == 12345678 && tv[2] == -1);
    }

    /* 6. VFS Overlay test */
    /* Create a temporary test file and overlay directory */
    mkdir("test_vfs_root", 0755);
    mkdir("test_vfs_overlay", 0755);
    FILE *f_orig = fopen("test_vfs_root/sample.txt", "w");
    assert(f_orig);
    fputs("ORIGINAL", f_orig);
    fclose(f_orig);

    FILE *f_over = fopen("test_vfs_overlay/sample.txt", "w");
    assert(f_over);
    fputs("OVERLAY_REPLACED", f_over);
    fclose(f_over);

    /* Without overlay */
    const char *resolved = port_vfs_resolve("test_vfs_root/sample.txt");
    assert(strcmp(resolved, "test_vfs_root/sample.txt") == 0);

    /* Add overlay mapping prefix "test_vfs_root" -> "test_vfs_overlay" */
    port_vfs_add_overlay("test_vfs_root", "test_vfs_overlay");
    resolved = port_vfs_resolve("test_vfs_root/sample.txt");
    assert(strcmp(resolved, "test_vfs_overlay/sample.txt") == 0);

    /* Verify sceOpen picks up the overlay */
    setenv("PORT_DISC_DIR", "test_vfs_root", 1);
    /* In host_file, sceOpen maps "cdrom0:sample.txt;1" to "test_vfs_root/sample.txt",
     * which then resolves through the VFS overlay to "test_vfs_overlay/sample.txt". */
    int fd = sceOpen("cdrom0:sample.txt;1", 1 /* SCE_RDONLY */);
    assert(fd >= 0);
    char readbuf[64] = {0};
    read(fd, readbuf, sizeof(readbuf) - 1);
    sceClose(fd);
    assert(strcmp(readbuf, "OVERLAY_REPLACED") == 0);

    /* Clean up temporary test files */
    unlink("test_vfs_root/sample.txt");
    unlink("test_vfs_overlay/sample.txt");
    rmdir("test_vfs_root");
    rmdir("test_vfs_overlay");

    test_gameplay();

    port_plugin_system_shutdown();
    printf("test_host_plugin: OK\n");
    return 0;
}
