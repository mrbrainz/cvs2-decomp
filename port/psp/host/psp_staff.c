/* PSP ending staff-roll port credit (P140 / P207 carried over from port/shims/host_staff.c). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "psp_staff.h"

__attribute__((weak)) void psp_log(const char *s) { (void)s; }
__attribute__((weak)) extern void *staff_ptr;
__attribute__((weak)) extern unsigned char staff_tbl[];
void __real_staff_roll01(void) __attribute__((weak));

static int g_staff_enabled = -1;

void psp_staff_init(int enabled) {
    g_staff_enabled = enabled ? 1 : 0;
}

int psp_staff_enabled(void) {
    if (g_staff_enabled < 0) {
        const char *e = getenv("PORT_STAFF_CREDIT");
        const char *pad = getenv("PORT_BOOT_PAD");
        g_staff_enabled = (e && *e) ? (*e != '0') : !(pad && *pad);
    }
    return g_staff_enabled;
}

static int encode_line(unsigned char *o, const unsigned char *codes, int ncodes, const char *text) {
    int n = 0;
    const char *c;
    if (ncodes > 0 && codes) {
        memcpy(o, codes, (size_t)ncodes);
        n += ncodes;
    }
    o[n++] = (unsigned char)(0xA0 + strlen(text));
    for (c = text; *c; c++) {
        if (*c == ' ') o[n++] = 0x7F;
        else if (*c == '&') o[n++] = 0x48;
        else o[n++] = (unsigned char)(*c - 'A');
    }
    o[n++] = 0xFE;
    return n;
}

int psp_staff_credit_lines(unsigned char *out, size_t cap) {
    static const unsigned char heading[] = { 0x91, 0x82 }; /* size 1, colour 2 */
    static const unsigned char name[] = { 0x90 };          /* size 0, colour 0 */
    unsigned char tmp[64];
    int n = 0;

    if (!out) return -1;
    tmp[n++] = 0xFE;
    n += encode_line(tmp + n, heading, 2, "DECOMP & PORT");
    tmp[n++] = 0xFE;
    n += encode_line(tmp + n, name, 1, "MR BRAINZ");
    n += encode_line(tmp + n, NULL, 0, "LLM VIBES");
    tmp[n++] = 0xFE;
    tmp[n++] = 0xFE;

    if ((size_t)n > cap) return -1;
    memcpy(out, tmp, (size_t)n);
    return n;
}

int psp_staff_hook(void **p_staff_ptr, const unsigned char *staff_tbl_ptr, size_t tbl_cap) {
    static unsigned char roll[64 + PSP_STAFF_TBL_SIZE];
    const unsigned char *end;
    int n;
    size_t t;

    if (!p_staff_ptr || !staff_tbl_ptr || !psp_staff_enabled())
        return 0;
    if (*p_staff_ptr != (const void *)staff_tbl_ptr)
        return 0;

    end = (const unsigned char *)memchr(staff_tbl_ptr, 0xFF, tbl_cap);
    if (!end || staff_tbl_ptr[0] != 0xFE) {
        psp_log("[staff] staff_tbl does not look like the roll script; credit not added\n");
        return -1;
    }

    t = (size_t)(end + 1 - staff_tbl_ptr);
    if (64 + t > sizeof roll)
        return -1;

    n = psp_staff_credit_lines(roll, sizeof roll);
    if (n < 0 || (size_t)n + t > sizeof roll)
        return -1;

    memcpy(roll + n, staff_tbl_ptr, t);
    *p_staff_ptr = roll;
    psp_log("[staff] staff roll starts; credit added\n");
    return 1;
}

/* Link-time --wrap=staff_roll01 for the full PSP game. */
void __wrap_staff_roll01(void) {
    if (&staff_ptr && staff_tbl)
        psp_staff_hook(&staff_ptr, staff_tbl, PSP_STAFF_TBL_SIZE);
    if (__real_staff_roll01)
        __real_staff_roll01();
}
