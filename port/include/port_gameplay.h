#ifndef PORT_GAMEPLAY_H
#define PORT_GAMEPLAY_H

/* Gameplay plugins (P147, docs/plugins.md "gameplay"): a plugin.json of kind "gameplay" names a rule module in its
 * pack (P188, port_rules.h: code that replaces rule hooks), AFS entries replaced from the pack folder and ELF data
 * patches by PS2 address. Native source port only. */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct PortDataPatch {
    uint32_t addr, len;
    const uint8_t *bytes;
} PortDataPatch;

/* Reads <save dir>/plugins.json and the enabled plugins under plugin_root (NULL: $CVS2_PLUGIN_DIR, else
 * <save dir>/plugins; save_dir NULL: port_save_dir()). At most one gameplay plugin is active (the first enabled
 * by id); refused manifests are logged to stderr and skipped. Returns 1 when one is active. */
int port_gameplay_load(const char *save_dir, const char *plugin_root);
void port_gameplay_reset(void);

const char *port_gameplay_id(void);  /* active plugin id, "" when none */
const char *port_gameplay_rules(void);   /* the active plugin's rule module file, "" when none */

/* Pack file replacing AFS<archive> entry fid: 1 and the path in out, else 0. */
int port_gameplay_afs_path(int archive, int fid, char *out, size_t n);

int port_gameplay_patch_count(void);
const PortDataPatch *port_gameplay_patch(int i);

/* Writes every data patch into the memory that holds guest addresses [base, base + size) at `mem`.
 * Returns the number applied, or -1 (nothing written) if a patch falls outside. */
int port_gameplay_apply_patches(void *mem, uint32_t base, uint32_t size);

#ifdef __cplusplus
}
#endif

#endif
