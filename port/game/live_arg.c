/* P65: missing call arguments in the native copy of a TU (port/tools/live_args.py pad_args).
   The PS2 call passed whatever its argument register held there (the enclosing function had no parameter to
   inherit, or the call is short of the in-scope declaration). The host passes 0 and logs the site, once, so a
   slice that reaches it says so; PORT_LIVE_ARG_STRICT=1 aborts instead. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SITES 64
static const char *seen[MAX_SITES];
static int nseen;

long port_live_arg(const char *site) {
    int i;
    for (i = 0; i < nseen; i++)
        if (!strcmp(seen[i], site)) return 0;
    if (nseen < MAX_SITES) seen[nseen++] = site;
    fprintf(stderr, "[live-arg] %s: PS2 register argument unknown on the host, passing 0\n", site);
    if (getenv("PORT_LIVE_ARG_STRICT")) abort();
    return 0;
}
