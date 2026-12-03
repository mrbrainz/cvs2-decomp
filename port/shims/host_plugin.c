/* In-process hook dispatcher, VFS overlay and HLE override table (P26).
 * Hooks are registered by built-in plugins only. Plugin manifests are
 * plugin.json (docs/plugins.md, P141); nothing here loads a manifest or a
 * native library (TD-112 retired plugin.toml and the dylib loader). */

#include "port_plugin.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <sys/stat.h>

/* -------------------------------------------------------------
 * VFS Overlay Implementation
 * ------------------------------------------------------------- */
#define PORT_MAX_VFS_MOUNTS 32

typedef struct VfsMount {
    char virtual_prefix[256];
    char host_path[512];
    bool used;
} VfsMount;

static VfsMount s_vfs_mounts[PORT_MAX_VFS_MOUNTS];
static char s_vfs_resolved_buf[1024];

bool port_vfs_add_overlay(const char *virtual_prefix, const char *host_path) {
    if (!virtual_prefix || !host_path) return false;
    for (int i = 0; i < PORT_MAX_VFS_MOUNTS; i++) {
        if (!s_vfs_mounts[i].used) {
            snprintf(s_vfs_mounts[i].virtual_prefix, sizeof(s_vfs_mounts[i].virtual_prefix), "%s", virtual_prefix);
            snprintf(s_vfs_mounts[i].host_path, sizeof(s_vfs_mounts[i].host_path), "%s", host_path);
            s_vfs_mounts[i].used = true;
            return true;
        }
    }
    return false;
}

void port_vfs_clear(void) {
    memset(s_vfs_mounts, 0, sizeof(s_vfs_mounts));
}

static void normalize_path(const char *in, char *out, size_t max_len) {
    size_t i = 0;
    while (*in && i + 1 < max_len) {
        char c = *in++;
        if (c == '\\') c = '/';
        out[i++] = c;
    }
    out[i] = '\0';
}

const char *port_vfs_resolve(const char *path) {
    if (!path || !*path) return path;

    char norm_input[512];
    normalize_path(path, norm_input, sizeof(norm_input));

    /* Search overlays in reverse registration order (latest overlay wins) */
    for (int i = PORT_MAX_VFS_MOUNTS - 1; i >= 0; i--) {
        if (!s_vfs_mounts[i].used) continue;

        const char *vpref = s_vfs_mounts[i].virtual_prefix;
        size_t vlen = strlen(vpref);

        /* Match prefix */
        if (strncasecmp(norm_input, vpref, vlen) == 0) {
            const char *rest = norm_input + vlen;
            while (*rest == '/') rest++;

            snprintf(s_vfs_resolved_buf, sizeof(s_vfs_resolved_buf), "%s/%s", s_vfs_mounts[i].host_path, rest);
            
            /* Check if file exists in overlay */
            struct stat st;
            if (stat(s_vfs_resolved_buf, &st) == 0) {
                return s_vfs_resolved_buf;
            }
        }
    }

    return path;
}

/* -------------------------------------------------------------
 * HLE Override Table Implementation
 * ------------------------------------------------------------- */
#define PORT_MAX_HLE_OVERRIDES 128

typedef struct HleOverrideEntry {
    char name[64];
    uint32_t guest_addr;
    void *host_fn;
    bool used;
} HleOverrideEntry;

static HleOverrideEntry s_hle_overrides[PORT_MAX_HLE_OVERRIDES];

bool port_hle_set_override(const char *func_name, uint32_t guest_addr, void *host_fn) {
    if (!host_fn) return false;

    /* Check if already present to update */
    for (int i = 0; i < PORT_MAX_HLE_OVERRIDES; i++) {
        if (s_hle_overrides[i].used) {
            if ((guest_addr && s_hle_overrides[i].guest_addr == guest_addr) ||
                (func_name && strcmp(s_hle_overrides[i].name, func_name) == 0)) {
                s_hle_overrides[i].host_fn = host_fn;
                if (func_name) snprintf(s_hle_overrides[i].name, sizeof(s_hle_overrides[i].name), "%s", func_name);
                if (guest_addr) s_hle_overrides[i].guest_addr = guest_addr;
                return true;
            }
        }
    }

    /* Insert new */
    for (int i = 0; i < PORT_MAX_HLE_OVERRIDES; i++) {
        if (!s_hle_overrides[i].used) {
            s_hle_overrides[i].guest_addr = guest_addr;
            s_hle_overrides[i].host_fn = host_fn;
            if (func_name) snprintf(s_hle_overrides[i].name, sizeof(s_hle_overrides[i].name), "%s", func_name);
            else s_hle_overrides[i].name[0] = '\0';
            s_hle_overrides[i].used = true;
            return true;
        }
    }
    return false;
}

void *port_hle_get_override(const char *func_name, uint32_t guest_addr) {
    for (int i = 0; i < PORT_MAX_HLE_OVERRIDES; i++) {
        if (!s_hle_overrides[i].used) continue;
        if (guest_addr && s_hle_overrides[i].guest_addr == guest_addr) {
            return s_hle_overrides[i].host_fn;
        }
        if (func_name && s_hle_overrides[i].name[0] && strcmp(s_hle_overrides[i].name, func_name) == 0) {
            return s_hle_overrides[i].host_fn;
        }
    }
    return NULL;
}

/* -------------------------------------------------------------
 * Hook Registration and Dispatch System
 * ------------------------------------------------------------- */
typedef struct HookRegistration {
    void *callback_fn;
    void *user_data;
    int priority;
    bool used;
} HookRegistration;

static HookRegistration s_hooks[PORT_HOOK_INPUT + 1][PORT_MAX_HOOKS];

static bool register_hook_internal(PortHookType type, void *callback_fn, void *user_data, int priority) {
    if ((int)type < 0 || type > PORT_HOOK_INPUT || !callback_fn) return false;

    HookRegistration *list = s_hooks[type];
    for (int i = 0; i < PORT_MAX_HOOKS; i++) {
        if (!list[i].used) {
            list[i].callback_fn = callback_fn;
            list[i].user_data = user_data;
            list[i].priority = priority;
            list[i].used = true;
            return true;
        }
    }
    return false;
}

static void unregister_hook_internal(PortHookType type, void *callback_fn) {
    if ((int)type < 0 || type > PORT_HOOK_INPUT || !callback_fn) return;

    HookRegistration *list = s_hooks[type];
    for (int i = 0; i < PORT_MAX_HOOKS; i++) {
        if (list[i].used && list[i].callback_fn == callback_fn) {
            list[i].used = false;
        }
    }
}

static void plugin_log(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    fprintf(stderr, "[port_plugin] ");
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\n");
    va_end(ap);
}

static const PortPluginAPI s_plugin_api = {
    PORT_PLUGIN_API_VERSION,
    register_hook_internal,
    unregister_hook_internal,
    port_vfs_add_overlay,
    port_hle_set_override,
    plugin_log
};

/* -------------------------------------------------------------
 * Plugin Dispatchers
 * ------------------------------------------------------------- */
void port_plugin_dispatch_frame_begin(uint64_t frame_num) {
    HookRegistration *list = s_hooks[PORT_HOOK_FRAME_BEGIN];
    for (int i = 0; i < PORT_MAX_HOOKS; i++) {
        if (list[i].used) {
            ((PortFrameHookFn)list[i].callback_fn)(list[i].user_data, frame_num);
        }
    }
}

void port_plugin_dispatch_frame_end(uint64_t frame_num) {
    HookRegistration *list = s_hooks[PORT_HOOK_FRAME_END];
    for (int i = 0; i < PORT_MAX_HOOKS; i++) {
        if (list[i].used) {
            ((PortFrameHookFn)list[i].callback_fn)(list[i].user_data, frame_num);
        }
    }
}

float port_plugin_dispatch_render_scale(float current_scale) {
    float scale = current_scale;
    HookRegistration *list = s_hooks[PORT_HOOK_RENDER_SCALE];
    for (int i = 0; i < PORT_MAX_HOOKS; i++) {
        if (list[i].used) {
            scale = ((PortRenderScaleHookFn)list[i].callback_fn)(list[i].user_data, scale);
        }
    }
    return scale;
}

bool port_plugin_dispatch_tex_upload(uint32_t hash, int w, int h, const void *src, void **out_replacement) {
    HookRegistration *list = s_hooks[PORT_HOOK_TEX_UPLOAD];
    for (int i = 0; i < PORT_MAX_HOOKS; i++) {
        if (list[i].used) {
            if (((PortTexUploadHookFn)list[i].callback_fn)(list[i].user_data, hash, w, h, src, out_replacement)) {
                return true;
            }
        }
    }
    return false;
}

const char *port_plugin_dispatch_file_open(const char *path) {
    /* First check explicit file open hooks */
    HookRegistration *list = s_hooks[PORT_HOOK_FILE_OPEN];
    for (int i = 0; i < PORT_MAX_HOOKS; i++) {
        if (list[i].used) {
            const char *rep = ((PortFileOpenHookFn)list[i].callback_fn)(list[i].user_data, path);
            if (rep) return rep;
        }
    }
    /* Fall back to VFS directory overlay resolution */
    return port_vfs_resolve(path);
}

void *port_plugin_dispatch_hle_override(const char *func_name, uint32_t guest_addr) {
    HookRegistration *list = s_hooks[PORT_HOOK_HLE_OVERRIDE];
    for (int i = 0; i < PORT_MAX_HOOKS; i++) {
        if (list[i].used) {
            void *rep = ((PortHleOverrideHookFn)list[i].callback_fn)(list[i].user_data, func_name, guest_addr);
            if (rep) return rep;
        }
    }
    return port_hle_get_override(func_name, guest_addr);
}

uint32_t port_plugin_dispatch_input(int port, uint32_t buttons) {
    uint32_t b = buttons;
    HookRegistration *list = s_hooks[PORT_HOOK_INPUT];
    for (int i = 0; i < PORT_MAX_HOOKS; i++) {
        if (list[i].used) {
            b = ((PortInputHookFn)list[i].callback_fn)(list[i].user_data, port, b);
        }
    }
    return b;
}

/* -------------------------------------------------------------
 * Plugin Loading & Builtins
 * ------------------------------------------------------------- */
typedef struct LoadedPlugin {
    PortPluginInfo info;
    PortPluginShutdownFn shutdown_fn;
    bool used;
} LoadedPlugin;

static LoadedPlugin s_loaded_plugins[PORT_MAX_PLUGINS];

/* Built-in Scale Plugin implementation */
static float s_scale_plugin_factor = 1.0f;

static float scale_plugin_hook(void *user_data, float cur) {
    (void)user_data;
    (void)cur;
    return s_scale_plugin_factor;
}

bool port_plugin_scale_init(const PortPluginAPI *api) {
    if (!api) return false;
    api->register_hook(PORT_HOOK_RENDER_SCALE, (void *)scale_plugin_hook, NULL, 0);
    return true;
}

void port_plugin_scale_set(float scale) {
    s_scale_plugin_factor = scale > 0.0f ? scale : 1.0f;
}

float port_plugin_scale_get(void) {
    return s_scale_plugin_factor;
}

/* System lifecycle */
bool port_plugin_system_init(void) {
    memset(s_hooks, 0, sizeof(s_hooks));
    memset(s_loaded_plugins, 0, sizeof(s_loaded_plugins));
    memset(s_hle_overrides, 0, sizeof(s_hle_overrides));
    port_vfs_clear();

    /* Register built-in scale plugin */
    PortPluginInfo scale_info;
    memset(&scale_info, 0, sizeof(scale_info));
    snprintf(scale_info.name, sizeof(scale_info.name), "builtin_scale");
    snprintf(scale_info.version, sizeof(scale_info.version), "1.0.0");
    scale_info.api_version = PORT_PLUGIN_API_VERSION;
    scale_info.order = 0;
    scale_info.scale_factor = 1.0f;
    port_plugin_register_builtin(&scale_info, port_plugin_scale_init, NULL);

    return true;
}

void port_plugin_system_shutdown(void) {
    for (int i = 0; i < PORT_MAX_PLUGINS; i++) {
        if (s_loaded_plugins[i].used) {
            if (s_loaded_plugins[i].shutdown_fn) {
                s_loaded_plugins[i].shutdown_fn();
            }
            s_loaded_plugins[i].used = false;
        }
    }
    memset(s_hooks, 0, sizeof(s_hooks));
    port_vfs_clear();
}

bool port_plugin_register_builtin(const PortPluginInfo *info, PortPluginInitFn init_fn, PortPluginShutdownFn shutdown_fn) {
    if (!info || !init_fn) return false;
    for (int i = 0; i < PORT_MAX_PLUGINS; i++) {
        if (!s_loaded_plugins[i].used) {
            s_loaded_plugins[i].info = *info;
            s_loaded_plugins[i].shutdown_fn = shutdown_fn;
            s_loaded_plugins[i].used = true;
            return init_fn(&s_plugin_api);
        }
    }
    return false;
}
