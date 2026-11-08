#ifndef PORT_PLUGIN_H
#define PORT_PLUGIN_H

/* CVS2 Port Plugin Architecture (P26)
 *
 * Provides a versioned C ABI and hook system for plugins, texture packs,
 * VFS overlays, and function overrides.
 *
 * Supports:
 * - Manifest-only plugins (plugin.toml): texture packs, data patches, VFS overlays.
 * - Native plugins (.dylib / .so / .dll): optional compiled code hooks.
 * - PSP tier: data overlays only (no native dylibs).
 * - Desktop tiers (macOS / Linux / Windows): full manifest + native support.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_PLUGIN_API_VERSION 1
#define PORT_MAX_PLUGINS        32
#define PORT_MAX_HOOKS          64

/* Hook types */
typedef enum PortHookType {
    PORT_HOOK_FRAME_BEGIN   = 0, /* void (*cb)(void *user_data, uint64_t frame_num) */
    PORT_HOOK_FRAME_END     = 1, /* void (*cb)(void *user_data, uint64_t frame_num) */
    PORT_HOOK_RENDER_SCALE  = 2, /* float (*cb)(void *user_data, float current_scale) */
    PORT_HOOK_TEX_UPLOAD    = 3, /* bool (*cb)(void *user_data, uint32_t hash, int w, int h, const void *src, void **out_replacement) */
    PORT_HOOK_FILE_OPEN     = 4, /* const char *(*cb)(void *user_data, const char *path) -> replacement path or NULL */
    PORT_HOOK_HLE_OVERRIDE  = 5, /* void *(*cb)(void *user_data, const char *func_name, uint32_t guest_addr) -> host fn ptr or NULL */
    PORT_HOOK_INPUT         = 6  /* uint32_t (*cb)(void *user_data, int port, uint32_t buttons) */
} PortHookType;

/* Function signatures for hooks */
typedef void (*PortFrameHookFn)(void *user_data, uint64_t frame_num);
typedef float (*PortRenderScaleHookFn)(void *user_data, float current_scale);
typedef bool (*PortTexUploadHookFn)(void *user_data, uint32_t hash, int w, int h, const void *src, void **out_replacement);
typedef const char *(*PortFileOpenHookFn)(void *user_data, const char *path);
typedef void *(*PortHleOverrideHookFn)(void *user_data, const char *func_name, uint32_t guest_addr);
typedef uint32_t (*PortInputHookFn)(void *user_data, int port, uint32_t buttons);

/* Plugin descriptor loaded from manifest or native module */
typedef struct PortPluginInfo {
    char        name[64];
    char        version[32];
    int         api_version;
    int         order;          /* execution order: lower runs earlier */
    bool        is_native;      /* true if backed by dylib/so/dll */
    char        vfs_root[256];  /* optional VFS overlay directory path */
    float       scale_factor;   /* optional default render scale factor */
    void       *handle;         /* dlopen handle if native */
} PortPluginInfo;

/* C ABI for native plugins */
typedef struct PortPluginAPI {
    int api_version;

    /* Registry functions callable by plugins */
    bool (*register_hook)(PortHookType type, void *callback_fn, void *user_data, int priority);
    void (*unregister_hook)(PortHookType type, void *callback_fn);
    bool (*register_vfs_overlay)(const char *virtual_prefix, const char *host_path);
    bool (*register_hle_override)(const char *func_name, uint32_t guest_addr, void *host_fn);

    /* Logging */
    void (*log)(const char *fmt, ...);
} PortPluginAPI;

/* Entry point expected from native plugins:
 * bool port_plugin_init(const PortPluginAPI *api);
 * void port_plugin_shutdown(void);
 */
typedef bool (*PortPluginInitFn)(const PortPluginAPI *api);
typedef void (*PortPluginShutdownFn)(void);

/* Plugin Manager API */
bool port_plugin_system_init(void);
void port_plugin_system_shutdown(void);

/* Load plugins from directory or manifest file */
bool port_plugin_load_dir(const char *dir_path);
bool port_plugin_load_manifest(const char *manifest_path);

/* Register built-in native plugin */
bool port_plugin_register_builtin(const PortPluginInfo *info, PortPluginInitFn init_fn, PortPluginShutdownFn shutdown_fn);

/* Dispatchers invoked by host engine */
void port_plugin_dispatch_frame_begin(uint64_t frame_num);
void port_plugin_dispatch_frame_end(uint64_t frame_num);
float port_plugin_dispatch_render_scale(float current_scale);
bool port_plugin_dispatch_tex_upload(uint32_t hash, int w, int h, const void *src, void **out_replacement);
const char *port_plugin_dispatch_file_open(const char *path);
void *port_plugin_dispatch_hle_override(const char *func_name, uint32_t guest_addr);
uint32_t port_plugin_dispatch_input(int port, uint32_t buttons);

/* VFS overlay query */
const char *port_vfs_resolve(const char *path);
bool port_vfs_add_overlay(const char *virtual_prefix, const char *host_path);
void port_vfs_clear(void);

/* HLE override query */
void *port_hle_get_override(const char *func_name, uint32_t guest_addr);
bool port_hle_set_override(const char *func_name, uint32_t guest_addr, void *host_fn);

/* Built-in Scale Plugin */
bool port_plugin_scale_init(const PortPluginAPI *api);
void port_plugin_scale_set(float scale);
float port_plugin_scale_get(void);

#ifdef __cplusplus
}
#endif

#endif /* PORT_PLUGIN_H */
