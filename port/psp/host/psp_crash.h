/* cvs2_crash.txt: reports of crashes, freezes and sessions that just stopped
 * (psp_crash.c, EABI32). Calls from the o32 host take <= 4 int/pointer args. */
#ifndef PSP_CRASH_H
#define PSP_CRASH_H

void psp_crash_init(void);                /* main(), once the game folder is known */
void psp_crash_run(int on);               /* settings.txt run_txt: keep cvs2_run.txt, or remove it from the game folder */
void psp_crash_prx(int on);               /* settings.txt crash_prx: load cvs2exc.prx, or remove it from the game folder */
void psp_crash_note(const char *s);       /* a log line, kept with the log off too */
void psp_crash_frame(unsigned frame);     /* each game frame */
void psp_crash_scene(const char *s);      /* on change: where the game is */
void psp_crash_test(int kind);            /* env.txt CRASHTEST, FREEZETEST: 1 crash, 2 freeze, 3 crash off the main thread, 4 freeze + HOME, Exit */
void psp_crash_home(void);                /* HOME, Exit, and the game did not end itself: reports a freeze */
void psp_crash_end(void);                 /* the game ends as it should */
#endif
