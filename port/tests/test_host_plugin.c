/* Unit tests for Plugin system, VFS overlay, and HLE overrides (P26). */

#include "port_plugin.h"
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

    /* 7. Manifest-only plugin loading test */
    mkdir("test_manifest_plugin", 0755);
    FILE *f_manifest = fopen("test_manifest_plugin/plugin.toml", "w");
    assert(f_manifest);
    fputs("[plugin]\n"
          "name = \"hires_pack\"\n"
          "version = \"1.2.0\"\n"
          "order = 10\n"
          "type = \"manifest\"\n"
          "\n"
          "[render]\n"
          "render_scale = 2.0\n"
          "\n"
          "[vfs]\n"
          "virtual = \"textures/ps2\"\n"
          "host = \"textures_hd\"\n", f_manifest);
    fclose(f_manifest);

    assert(port_plugin_load_manifest("test_manifest_plugin/plugin.toml"));
    assert(port_plugin_scale_get() == 2.0f);

    /* Clean up temporary test files */
    unlink("test_vfs_root/sample.txt");
    unlink("test_vfs_overlay/sample.txt");
    unlink("test_manifest_plugin/plugin.toml");
    rmdir("test_vfs_root");
    rmdir("test_vfs_overlay");
    rmdir("test_manifest_plugin");

    port_plugin_system_shutdown();
    printf("test_host_plugin: OK\n");
    return 0;
}
