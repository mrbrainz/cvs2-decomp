/* scecdgeterror/sceCdGetError ee-gcc2.9-991111 -O2 -G0 */
extern char _sceCd_cd_scmd[];
extern int _sceCd_scmdrdata[];
extern int _sceCd_scmd_semid;
int _sceCd_scmd_prechk(int);
int SignalSema(int);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

int sceCdGetError(void) {
    int ret;

    if (_sceCd_scmd_prechk(3) == 0) return -1;
    if (sceSifCallRpc(_sceCd_cd_scmd, 4, 0, 0, 0, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return -1;
    }
    ret = *(int *)((unsigned int)_sceCd_scmdrdata | 0x20000000);
    SignalSema(_sceCd_scmd_semid);
    return ret;
}
