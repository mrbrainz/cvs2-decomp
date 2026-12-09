/* scecdreadclock/sceCdReadClock ee-gcc2.9-991111 -O2 -G0 */
typedef struct {
    unsigned char stat, second, minute, hour, pad, day, month, year;
} sceCdCLOCK;

extern int SCE_CD_debug;
extern int _sceCd_scmd_semid;
extern int _sceCd_scmdrdata[];
extern int _sceCd_cd_scmd[];
extern const char D_003C02C8[];
extern const char D_003C02E8[];
extern int _sceCd_scmd_prechk(int cmd);
extern int scePrintf(const char *fmt, ...);
extern int SignalSema(int sid);
extern int sceSifCallRpc(void *cd, unsigned int fno, unsigned int mode, void *send, int ssize,
                         void *receive, int rsize, void (*end_func)(void *), void *end_para);

#define UNCACHED(p) ((void *)((unsigned int)(p) | 0x20000000))

int sceCdReadClock(sceCdCLOCK *rtc)
{
    int ret;

    if (_sceCd_scmd_prechk(15) == 0)
        return 0;
    if (SCE_CD_debug > 0)
        scePrintf(D_003C02C8);
    if (sceSifCallRpc(_sceCd_cd_scmd, 1, 0, 0, 0, _sceCd_scmdrdata, 16, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return 0;
    }
    *rtc = *(sceCdCLOCK *)UNCACHED(&_sceCd_scmdrdata[1]);
    if (SCE_CD_debug > 0)
        scePrintf(D_003C02E8);
    ret = *(int *)UNCACHED(_sceCd_scmdrdata);
    SignalSema(_sceCd_scmd_semid);
    return ret;
}
