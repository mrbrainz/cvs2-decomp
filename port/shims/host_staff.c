/* P207: the port credit as the first entry of the ending staff roll (native port only; the recomp's P140,
 * git show 0069085d:port/recomp/probe.cpp install_staff_credit; docs/native-port.md "Port credit in the staff roll").
 *
 * staff_roll00 0x2D2EA0 points staff_ptr 0x3F25FC at staff_tbl 0x398B90 (0x834 bytes, a byte script); staff_roll01
 * 0x2D3040 emits one line every wait_time_tbl ticks (src/staff.c). Script codes: < 0x80 glyph (0x00-0x19 A-Z, 0x48 &,
 * 0x7F space), 0x8n colour n, 0x9n size n, 0xA0+n centre n glyphs, 0xF1 start the end models, 0xFE end of line,
 * 0xFF end of roll. This staff_roll01 wins over the matched one (port/tools/wasm_link.py "shim wins"): while
 * staff_ptr still points at the table start (the roll was just set up) it points staff_ptr at our lines followed by
 * a copy of the game's own table, so DECOMP & PORT (red heading) over MR BRAINZ and LLM VIBES opens the roll and the
 * game's entries follow unchanged, drawn by the game itself. The disc data is untouched.
 *
 * On by default; PORT_STAFF_CREDIT=0 turns it off. Like the save flow (host_save.c), it is off by default when
 * PORT_BOOT_PAD replays a pad script, so the mode sweep keeps the baseline's timing past the ending
 * (PORT_STAFF_CREDIT=1 turns it on there). */
#if defined(__wasm__)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern void *staff_ptr;
extern unsigned char staff_tbl[];
void staff_roll01__matched(void);

#define STAFF_TBL_SIZE 0x834

static int credit_on(void) {
    static int v = -1;
    if (v < 0) {
        const char *e = getenv("PORT_STAFF_CREDIT"), *pad = getenv("PORT_BOOT_PAD");
        v = e && *e ? *e != '0' : !(pad && *pad);
    }
    return v;
}

/* one line: codes, then the text centred (0xA0 + glyphs), then end of line */
static int line(unsigned char *o, const unsigned char *codes, int ncodes, const char *text) {
    int n = 0;
    const char *c;
    memcpy(o, codes, (size_t)ncodes);
    n += ncodes;
    o[n++] = (unsigned char)(0xA0 + strlen(text));
    for (c = text; *c; c++) o[n++] = *c == ' ' ? 0x7F : *c == '&' ? 0x48 : (unsigned char)(*c - 'A');
    o[n++] = 0xFE;
    return n;
}

static int credit_lines(unsigned char *o) {
    static const unsigned char heading[] = { 0x91, 0x82 };   /* size 1, colour 2: the game's section heading style */
    static const unsigned char name[] = { 0x90 };            /* size 0, colour 0: the game's name style */
    int n = 0;
    o[n++] = 0xFE;                                           /* the opening blank line, as the game's table starts */
    n += line(o + n, heading, 2, "DECOMP & PORT");
    o[n++] = 0xFE;
    n += line(o + n, name, 1, "MR BRAINZ");
    n += line(o + n, NULL, 0, "LLM VIBES");
    o[n++] = 0xFE;                                           /* with the table's own opening blank: 3 blanks */
    o[n++] = 0xFE;
    return n;
}

void staff_roll01(void) {
    static unsigned char roll[64 + STAFF_TBL_SIZE];
    if (staff_ptr == (void *)staff_tbl && credit_on()) {
        const unsigned char *end = memchr(staff_tbl, 0xFF, STAFF_TBL_SIZE);
        if (!end || staff_tbl[0] != 0xFE) {
            fprintf(stderr, "[staff] staff_tbl does not look like the roll script; credit not added\n");
        } else {
            int n = credit_lines(roll);
            size_t t = (size_t)(end + 1 - staff_tbl);
            memcpy(roll + n, staff_tbl, t);
            staff_ptr = roll;
            fprintf(stderr, "[staff] staff roll starts; credit added (%d + %zu bytes)\n", n, t);
        }
    }
    staff_roll01__matched();
}
#endif
