/* scecd/sceCdNcmdDiskReady ee-gcc2.9-991111 -O2 -G0 */
struct SemaParam { int currentCount, maxCount, initCount, numWaitThreads; unsigned int attr, option; };
int CreateSema(struct SemaParam *);
int WaitSema(int);
int DeleteSema(int);
int iSignalSema(int);
int SignalSema(int);
extern char _sceCd_cd_ncmd[];
extern int _sceCd_ncmdrdata[];
extern int _sceCd_ncmd_semid;
int _sceCd_ncmd_prechk(int);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

int sceCdNcmdDiskReady(void) {
    int ret;

    if (_sceCd_ncmd_prechk(2) == 0) return 0;
    if (sceSifCallRpc(_sceCd_cd_ncmd, 0xE, 0, 0, 0, _sceCd_ncmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    ret = *(int *)((unsigned int)_sceCd_ncmdrdata | 0x20000000);
    SignalSema(_sceCd_ncmd_semid);
    return ret;
}
