/* scecd/_sceCd_cd_callback ee-gcc2.9-991111 -O2 -G0 */
struct SemaParam { int currentCount, maxCount, initCount, numWaitThreads; unsigned int attr, option; };
int CreateSema(struct SemaParam *);
int WaitSema(int);
int DeleteSema(int);
int iSignalSema(int);
int SignalSema(int);
extern volatile int sceCdCbfunc_num, sceCdCbfunc_number, _sceCd_c_cb_sem;
extern volatile int _sceCd_ncmd_semid, cb_thid, cb_semid;
extern void (*D_003F6980)(int);

void _sceCd_cd_callback(int *data) {
    sceCdCbfunc_num = *data;
    sceCdCbfunc_number = sceCdCbfunc_num;
    if (sceCdCbfunc_num == 11) {
        sceCdCbfunc_num = 0;
        _sceCd_c_cb_sem = 0;
        return;
    }
    iSignalSema(_sceCd_ncmd_semid);
    if (cb_thid && D_003F6980) {
        iSignalSema(cb_semid);
    } else {
        _sceCd_c_cb_sem = 0;
    }
    sceCdCbfunc_num = 0;
}
