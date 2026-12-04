#ifndef PORT_RULES_H
#define PORT_RULES_H
/* P188: gameplay rule modules (shims/host_rules.c, docs/plugins.md "Rule modules"). wasm32 native port only. */
#ifdef __cplusplus
extern "C" {
#endif
/* Loads the rule module at path for plugin id and switches on the hooks it exports. Returns 0, or the reason it
 * was refused (nothing switched on). */
const char *port_rules_load(const char *path, const char *id);
void port_rules_reset(void);   /* every hook back to vanilla */
int port_rules_hooks(void);    /* hooks the loaded module overrides (0 = vanilla) */
/* Called by the dispatchers tools/rule_hooks.py writes: hook K with raw wasm argument values. */
unsigned long long port_rules_call(int hook, const unsigned long long *args);
#ifdef __cplusplus
}
#endif
#endif
