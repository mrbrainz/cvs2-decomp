/* P209: pad scripts round-trip: random per-flip buttons on both pads, written as runs (port_pad_script_write) and read
   back flip by flip (port_pad_script_held, the parser PORT_BOOT_PAD uses), plus the recomp-era syntax. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_padscript.h"

static int fails;
#define CHECK(c) do { if (!(c)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)

#define FLIPS 3000
static unsigned want[FLIPS + 1][2];
static PortPadRun runs[2 * FLIPS];
static char text[1 << 20];

int main(void) {
    unsigned h[2], f, seed = 12345;
    size_t n = 0, entries;
    FILE *t;
    int trial;
    port_pad_script_held("596:8:2,622:8:1,1150:10:1:0,1160:4000:3:1", 597, h);
    CHECK(h[0] == 8 && h[1] == 8);
    port_pad_script_held("596:8:2,622:8:1,1150:10:1:0,1160:4000:3:1", 598, h);
    CHECK(h[0] == 0 && h[1] == 0);
    port_pad_script_held("596:8:2,622:8:1,1150:10:1:0,1160:4000:3:1", 1150, h);
    CHECK(h[0] == 0x10 && h[1] == 0);
    port_pad_script_held("596:8:2,622:8:1,1150:10:1:0,1160:4000:3:1", 1162, h);
    CHECK(h[0] == 0 && h[1] == 0x4000);
    port_pad_script_held("10:10:5,12:20:1:1", 12, h);   /* overlapping entries OR */
    CHECK(h[0] == 0x10 && h[1] == 0x30);
    port_pad_script_held(NULL, 1, h);
    CHECK(h[0] == 0 && h[1] == 0);
    for (trial = 0; trial < 20; trial++) {
        n = 0;
        for (f = 1; f <= FLIPS; f++) {
            seed = seed * 1103515245u + 12345u;
            if (f == 1 || (seed >> 16) % 7 == 0) {   /* change now and then; sometimes both pads the same */
                unsigned a = (seed >> 3) % 5 ? (seed >> 8) & 0xFFFF : 0, b = (seed >> 5) % 3 ? a : (seed >> 12) & 0xFFFF;
                want[f][0] = a; want[f][1] = b;
            } else { want[f][0] = want[f - 1][0]; want[f][1] = want[f - 1][1]; }
            if (!n || want[f][0] != runs[n - 1].buttons[0] || want[f][1] != runs[n - 1].buttons[1]) {
                runs[n].flip = f; runs[n].buttons[0] = want[f][0]; runs[n].buttons[1] = want[f][1]; n++;
            }
        }
        t = tmpfile();
        entries = port_pad_script_write(t, runs, n, FLIPS + 1);
        rewind(t);
        memset(text, 0, sizeof text);
        CHECK(fread(text, 1, sizeof text - 1, t) > 0 || entries == 0);
        fclose(t);
        for (f = 1; f <= FLIPS + 5; f++) {
            port_pad_script_held(text, f, h);
            if (f <= FLIPS) { CHECK(h[0] == want[f][0] && h[1] == want[f][1]); }
            else CHECK(h[0] == 0 && h[1] == 0);
            if (fails > 5) break;
        }
        port_pad_script_held(text, 0, h);
        CHECK(h[0] == 0 && h[1] == 0);
    }
    if (fails) { fprintf(stderr, "test_pad_script: %d failures\n", fails); return 1; }
    printf("test_pad_script: OK (20 random recordings of %d flips)\n", FLIPS);
    return 0;
}
