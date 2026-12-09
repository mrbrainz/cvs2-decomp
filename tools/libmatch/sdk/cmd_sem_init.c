/* scecd/cmd_sem_init ee-gcc2.9-991111+as2.96 -O2 -G0 */
struct SemaParam { int currentCount, maxCount, initCount, numWaitThreads; unsigned int attr, option; };
int CreateSema(struct SemaParam *);
extern volatile int _sceCd_ncmd_semid;
extern int _sceCd_scmd_semid;
extern volatile int cb_semid;
extern volatile int _sceCd_c_cb_sem;
void cmd_sem_init(void) {
    struct SemaParam sp;
    if (_sceCd_ncmd_semid != -1 && _sceCd_scmd_semid != -1) return;
    sp.initCount = 1;
    sp.maxCount = 1;
    sp.option = 0;
    _sceCd_ncmd_semid = CreateSema(&sp);
    _sceCd_scmd_semid = CreateSema(&sp);
    sp.initCount = 0;
    cb_semid = CreateSema(&sp);
    _sceCd_c_cb_sem = 0;
}
