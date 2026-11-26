/* scecd/sceCdSyncS — ee-gcc2.9-991111 -O2 -G0 */
extern char _sceCd_cd_scmd[];
extern int SCE_CD_debug;
extern char D_003C01D8[];
int scePrintf(const char *, ...);
int sceSifCheckStatRpc(void *);
void sceCdDelayThread(int);
int sceCdSyncS(int mode) {
    if (mode == 0) {
        if (SCE_CD_debug > 0) scePrintf(D_003C01D8);
        while (sceSifCheckStatRpc(_sceCd_cd_scmd)) sceCdDelayThread(60);
        return 0;
    }
    return sceSifCheckStatRpc(_sceCd_cd_scmd);
}
