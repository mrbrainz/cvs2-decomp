/* P209: pad scripts (port/include/port_padscript.h): the parser PORT_BOOT_PAD replays and the writer the native
   host records with, so a recording replays to the same buttons on every flip (tests/test_pad_script.c). */
#include <stdio.h>
#include "port_padscript.h"

void port_pad_script_held(const char *p, unsigned flip, unsigned held[2]) {
    unsigned at, mask, len, port;
    int used, k;
    held[0] = held[1] = 0;
    while (p && sscanf(p, "%u:%x:%u%n", &at, &mask, &len, &used) == 3) {
        p += used;
        port = 2;
        if (sscanf(p, ":%u%n", &port, &used) == 1) p += used;
        if (flip >= at && flip < at + len)
            for (k = 0; k < 2; k++)
                if (port > 1 || port == (unsigned)k) held[k] |= mask;
        if (*p == ',') p++;
    }
}

size_t port_pad_script_write(FILE *f, const PortPadRun *runs, size_t n, unsigned end_flip) {
    size_t i, entries = 0;
    int k;
    for (i = 0; i < n; i++) {
        unsigned from = runs[i].flip, to = i + 1 < n ? runs[i + 1].flip : end_flip;
        const unsigned *b = runs[i].buttons;
        if (to <= from) continue;
        if (b[0] && b[0] == b[1]) {
            fprintf(f, "%s%u:%x:%u", entries++ ? "," : "", from, b[0], to - from);
            continue;
        }
        for (k = 0; k < 2; k++)
            if (b[k]) fprintf(f, "%s%u:%x:%u:%d", entries++ ? "," : "", from, b[k], to - from, k);
    }
    return entries;
}
