/* scecd/sceCdSync ee-gcc2.9-991111 -O2 -G0 */
extern char _sceCd_cd_ncmd[];
extern int SCE_CD_debug;
extern volatile int _sceCd_c_cb_sem;
extern char D_003C01C8[];
int scePrintf(const char *, ...);
int sceSifCheckStatRpc(void *);
void sceCdDelayThread(int);

int sceCdSync(int mode) {
    if (mode == 0) {
        if (SCE_CD_debug > 0) scePrintf(D_003C01C8);
        while (_sceCd_c_cb_sem || sceSifCheckStatRpc(_sceCd_cd_ncmd)) sceCdDelayThread(60);
        return 0;
    }
    if (_sceCd_c_cb_sem || sceSifCheckStatRpc(_sceCd_cd_ncmd)) return 1;
    return 0;
}
