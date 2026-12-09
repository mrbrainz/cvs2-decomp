/* scecdbreak/sceCdBreak ee-gcc2.9-991111 -O2 -G0 */
extern char _sceCd_cd_scmd[];
extern int _sceCd_scmdrdata[];
extern volatile int _sceCd_scmd_semid;
extern volatile int sceCdCbfunc_num;
int _sceCd_scmd_prechk(int);
int SignalSema(int);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

int sceCdBreak(void) {
    int ret;

    if (_sceCd_scmd_prechk(0x1E) == 0) return 0;
    sceCdCbfunc_num = 8;
    if (sceSifCallRpc(_sceCd_cd_scmd, 0x16, 0, 0, 0, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        sceCdCbfunc_num = 0;
        return 0;
    }
    sceCdCbfunc_num = 0;
    ret = *(int *)((unsigned int)_sceCd_scmdrdata | 0x20000000);
    SignalSema(_sceCd_scmd_semid);
    return ret;
}
