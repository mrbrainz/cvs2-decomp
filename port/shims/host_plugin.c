/* Plugin subsystem, VFS overlay, and HLE override dispatcher (P26). */

#include "port_plugin.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>
#include <sys/stat.h>

#if !defined(_WIN32)
#include <dlfcn.h>
#include <dirent.h>
#endif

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
#if !defined(_WIN32)
            if (s_loaded_plugins[i].info.handle) {
                dlclose(s_loaded_plugins[i].info.handle);
            }
#endif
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

/* Simple parser helper: trim leading/trailing whitespace and quotes */
static char *trim_str(char *s) {
    while (isspace((unsigned char)*s) || *s == '"' || *s == '\'') s++;
    char *end = s + strlen(s);
    while (end > s && (isspace((unsigned char)*(end - 1)) || *(end - 1) == '"' || *(end - 1) == '\'')) {
        end--;
    }
    *end = '\0';
    return s;
}

/* Manifest parser: parses plugin.toml */
bool port_plugin_load_manifest(const char *manifest_path) {
    FILE *fp = fopen(manifest_path, "r");
    if (!fp) return false;

    PortPluginInfo info;
    memset(&info, 0, sizeof(info));
    info.api_version = PORT_PLUGIN_API_VERSION;
    info.scale_factor = 1.0f;

    char line[512];
    char section[64] = "";
    char dylib_path[512] = "";
    char vfs_virtual[256] = "";
    char vfs_host[512] = "";

    /* Determine base directory of manifest */
    char base_dir[512] = "";
    const char *last_slash = strrchr(manifest_path, '/');
    if (!last_slash) last_slash = strrchr(manifest_path, '\\');
    if (last_slash) {
        size_t dirlen = (size_t)(last_slash - manifest_path);
        if (dirlen < sizeof(base_dir)) {
            memcpy(base_dir, manifest_path, dirlen);
            base_dir[dirlen] = '\0';
        }
    } else {
        snprintf(base_dir, sizeof(base_dir), ".");
    }

    while (fgets(line, sizeof(line), fp)) {
        char *p = line;
        while (isspace((unsigned char)*p)) p++;
        if (*p == '#' || *p == ';' || *p == '\0') continue;

        if (*p == '[') {
            char *close_bracket = strchr(p, ']');
            if (close_bracket) {
                *close_bracket = '\0';
                snprintf(section, sizeof(section), "%s", trim_str(p + 1));
            }
            continue;
        }

        char *eq = strchr(p, '=');
        if (!eq) continue;
        *eq = '\0';
        char *key = trim_str(p);
        char *val = trim_str(eq + 1);

        if (strcmp(section, "plugin") == 0) {
            if (strcmp(key, "name") == 0) snprintf(info.name, sizeof(info.name), "%s", val);
            else if (strcmp(key, "version") == 0) snprintf(info.version, sizeof(info.version), "%s", val);
            else if (strcmp(key, "api_version") == 0) info.api_version = atoi(val);
            else if (strcmp(key, "order") == 0) info.order = atoi(val);
            else if (strcmp(key, "type") == 0) {
                if (strcmp(val, "native") == 0) info.is_native = true;
            }
            else if (strcmp(key, "dylib") == 0 || strcmp(key, "library") == 0) {
                snprintf(dylib_path, sizeof(dylib_path), "%s", val);
                info.is_native = true;
            }
        } else if (strcmp(section, "vfs") == 0) {
            if (strcmp(key, "virtual") == 0) snprintf(vfs_virtual, sizeof(vfs_virtual), "%s", val);
            else if (strcmp(key, "host") == 0 || strcmp(key, "dir") == 0) {
                if (val[0] == '/' || val[0] == '\\' || (isalpha((unsigned char)val[0]) && val[1] == ':')) {
                    snprintf(vfs_host, sizeof(vfs_host), "%s", val);
                } else {
                    snprintf(vfs_host, sizeof(vfs_host), "%s/%s", base_dir, val);
                }
            }
        } else if (strcmp(section, "render") == 0 || strcmp(section, "hooks") == 0) {
            if (strcmp(key, "render_scale") == 0 || strcmp(key, "scale") == 0) {
                info.scale_factor = (float)atof(val);
            }
        }
    }
    fclose(fp);

    /* If manifest specified VFS overlay, mount it */
    if (vfs_virtual[0] && vfs_host[0]) {
        port_vfs_add_overlay(vfs_virtual, vfs_host);
        snprintf(info.vfs_root, sizeof(info.vfs_root), "%s", vfs_host);
    } else if (vfs_host[0]) {
        port_vfs_add_overlay("", vfs_host);
        snprintf(info.vfs_root, sizeof(info.vfs_root), "%s", vfs_host);
    }

    /* Apply default render scale if specified */
    if (info.scale_factor != 1.0f) {
        port_plugin_scale_set(info.scale_factor);
    }

    /* If native plugin, load dynamic library */
    if (info.is_native && dylib_path[0]) {
#if !defined(_WIN32)
        char full_dylib[1024];
        if (dylib_path[0] == '/') snprintf(full_dylib, sizeof(full_dylib), "%s", dylib_path);
        else snprintf(full_dylib, sizeof(full_dylib), "%s/%s", base_dir, dylib_path);

        void *handle = dlopen(full_dylib, RTLD_NOW);
        if (!handle) {
            plugin_log("failed to load native plugin %s: %s", full_dylib, dlerror());
            return false;
        }
        info.handle = handle;
        PortPluginInitFn init_fn = (PortPluginInitFn)dlsym(handle, "port_plugin_init");
        PortPluginShutdownFn shutdown_fn = (PortPluginShutdownFn)dlsym(handle, "port_plugin_shutdown");
        if (init_fn) {
            init_fn(&s_plugin_api);
        }
#endif
    }

    /* Store plugin info */
    for (int i = 0; i < PORT_MAX_PLUGINS; i++) {
        if (!s_loaded_plugins[i].used) {
            s_loaded_plugins[i].info = info;
            s_loaded_plugins[i].used = true;
            return true;
        }
    }
    return true;
}

bool port_plugin_load_dir(const char *dir_path) {
#if !defined(_WIN32)
    DIR *dir = opendir(dir_path);
    if (!dir) return false;

    struct dirent *ent;
    char path[1024];
    while ((ent = readdir(dir)) != NULL) {
        if (ent->d_name[0] == '.') continue;
        snprintf(path, sizeof(path), "%s/%s/plugin.toml", dir_path, ent->d_name);
        struct stat st;
        if (stat(path, &st) == 0) {
            port_plugin_load_manifest(path);
        }
    }
    closedir(dir);
    return true;
#else
    (void)dir_path;
    return false;
#endif
}
