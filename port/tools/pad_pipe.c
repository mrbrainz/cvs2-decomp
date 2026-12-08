/* P224: a player program drives the pads from outside the game (port/tools/arcade_bot.py). Inert unless PORT_PAD_PIPE
 * is set; boot_slice.c calls pad_pipe_on_input() after its pad script, once a frame.
 *
 *   PORT_PAD_PIPE=prefix   named pipes <prefix>.in (commands) and <prefix>.out (answers), one line each way
 *     hello line out:  "hello name=addr ..." (hex addresses of the objects a player program looks at)
 *     each frame out:  "flip N" (PORT_BOOT_PAD's flip number of the pads about to be set)
 *     in:  "r ADDR LEN"  answers LEN bytes as hex;  "p MASK0 MASK1"  sets both pads (hex) and lets the frame run;
 *          "q"  ends the run
 * There is no command that writes memory: the pads are the only thing the program controls, so its presses are a
 * PORT_BOOT_PAD script that plays the same run on the game alone. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "common.h"
#include "plw.h"

extern unsigned char SystemWork[];
extern SELECT_WORK SelectWork;
extern CS_OPTION_WORK CS_Option_Work;
extern s32 cursor_point[][2];
extern s8 stage_type;
extern s32 UsePlayer[2];
extern s32 Work_chain_top[];
void port_pad_set_keys(int port, unsigned buttons);

void pad_pipe_on_input(unsigned flip) {
    static FILE *in, *out;
    static int on = -1;
    char line[128];
    if (on < 0) {
        const char *p = getenv("PORT_PAD_PIPE");
        on = p && *p;
        if (on) {
            snprintf(line, sizeof line, "%s.out", p);
            if (!(out = fopen(line, "w"))) { perror(line); exit(2); }
            snprintf(line, sizeof line, "%s.in", p);
            if (!(in = fopen(line, "r"))) { perror(line); exit(2); }
            fprintf(out, "hello Sys=%x player_work=%x SelectWork=%x CS_Option_Work=%x cursor_point=%x stage_type=%x "
                    "UsePlayer=%x Work_chain_top=%x\n", (unsigned)(uintptr_t)SystemWork, (unsigned)(uintptr_t)player_work,
                    (unsigned)(uintptr_t)&SelectWork, (unsigned)(uintptr_t)&CS_Option_Work,
                    (unsigned)(uintptr_t)cursor_point, (unsigned)(uintptr_t)&stage_type, (unsigned)(uintptr_t)UsePlayer,
                    (unsigned)(uintptr_t)Work_chain_top);
        }
    }
    if (!on) return;
    fprintf(out, "flip %u\n", flip);
    fflush(out);
    while (fgets(line, sizeof line, in)) {
        unsigned a, b;
        if (sscanf(line, "r %x %x", &a, &b) == 2) {
            const unsigned char *p = (const unsigned char *)(uintptr_t)a;
            while (b--) {
                fputc("0123456789abcdef"[*p >> 4], out);
                fputc("0123456789abcdef"[*p++ & 15], out);
            }
            fputc('\n', out);
            fflush(out);
        } else if (sscanf(line, "p %x %x", &a, &b) == 2) {
            port_pad_set_keys(0, a);
            port_pad_set_keys(1, b);
            return;
        } else if (*line == 'q') break;
        else { fprintf(stderr, "pad_pipe: bad command %s", line); exit(2); }
    }
    fflush(NULL);
    exit(0);
}
