/* scecd/sceCdMmode ee-gcc2.9-991111 -O2 -G0 */
extern char _sceCd_cd_scmd[];
extern int _sceCd_scmdrdata[], _sceCd_scmdsdata[];
extern int _sceCd_scmd_semid;
int _sceCd_scmd_prechk(int);
int SignalSema(int);
void sceSifWriteBackDCache(void *, int);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

int sceCdMmode(int media) {
    int *send = _sceCd_scmdsdata;
    int ret;

    if (_sceCd_scmd_prechk(0x22) == 0) return 0;
    send[0] = media;
    sceSifWriteBackDCache(send, 4);
    if (sceSifCallRpc(_sceCd_cd_scmd, 0x22, 0, send, 4, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return 0;
    }
    ret = *(int *)((unsigned int)_sceCd_scmdrdata | 0x20000000);
    SignalSema(_sceCd_scmd_semid);
    return ret;
}
