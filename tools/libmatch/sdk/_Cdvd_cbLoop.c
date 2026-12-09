/* scecd/_Cdvd_cbLoop ee-gcc2.9-991111+as2.96 -O2 -G0 */
int WaitSema(int);
void ExitDeleteThread(void);
int scePrintf(const char *, ...);
extern char D_003C00F0[];
extern void (* D_003F6980)(int);
extern int D_003F698C;
extern int SCE_CD_debug;
extern int cb_semid;
extern int cb_thid;
extern int sceCdCbfunc_num;
extern volatile int sceCdCbfunc_number;
extern volatile int _sceCd_c_cb_sem;

void _Cdvd_cbLoop(void) {
    while (1) {
        WaitSema(cb_semid);
        if (sceCdCbfunc_num == -1) {
            _sceCd_c_cb_sem = 0;
            sceCdCbfunc_num = 0;
            cb_thid = 0;
            D_003F698C = 0;
            ExitDeleteThread();
        }
        if (SCE_CD_debug > 0) scePrintf(D_003C00F0, D_003F6980, sceCdCbfunc_number);
        if (D_003F6980 && sceCdCbfunc_number) D_003F6980(sceCdCbfunc_number);
        _sceCd_c_cb_sem = 0;
    }
}
