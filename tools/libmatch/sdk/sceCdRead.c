/* scecdread/sceCdRead ee-gcc2.9-991111+as2.96 -O2 -G0 */
typedef struct { unsigned char trycount, spindlctrl, datapattern, pad; } sceCdRMode;
typedef struct {
    unsigned int lbn;
    unsigned int sectors;
    void *buffer;
    sceCdRMode mode;
    void *intr_data;
    void *cur_pos;
} ReadSend;
extern ReadSend _sceCd_ncmdsdata;
extern volatile int _sceCd_ee_read_mode;
extern char _sceCd_rd_intr_data[];
extern unsigned int _sceCd_Read_cur_pos;
extern int SCE_CD_debug;
extern volatile int sceCdCbfunc_num;
extern volatile int _sceCd_c_cb_sem;
extern volatile int _sceCd_ncmd_semid;
extern char _sceCd_cd_ncmd[];
extern const char D_003C02A0[];
extern const char D_003C02B8[];
int _sceCd_ncmd_prechk(int);
int sceCdNcmdDiskReady(void);
void _sceCd_cd_read_intr(void *);
int SignalSema(int);
int scePrintf(const char *, ...);
void sceSifWriteBackDCache(void *, int);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void (*)(void *), void *);

int sceCdRead(unsigned int lbn, unsigned int sectors, void *buffer, sceCdRMode *mode) {
    ReadSend *send = &_sceCd_ncmdsdata;
    int size;

    if (!(_sceCd_ee_read_mode & 1)) {
        if (sceCdNcmdDiskReady() == 6) return 0;
    }
    if (_sceCd_ncmd_prechk(4) == 0) return 0;
    send->lbn = lbn;
    send->sectors = sectors;
    send->buffer = buffer;
    send->mode.trycount = mode->trycount;
    send->mode.spindlctrl = mode->spindlctrl;
    send->mode.datapattern = mode->datapattern;
    send->intr_data = _sceCd_rd_intr_data;
    send->cur_pos = &_sceCd_Read_cur_pos;
    switch (mode->datapattern) {
    case 1:
        size = sectors * 2328;
        break;
    case 2:
        size = sectors * 2340;
        break;
    case 0:
    default:
        size = sectors * 2048;
        break;
    }
    _sceCd_Read_cur_pos = 0;
    if (!(_sceCd_ee_read_mode & 2)) sceSifWriteBackDCache(buffer, size);
    sceSifWriteBackDCache(_sceCd_rd_intr_data, 0x90);
    sceSifWriteBackDCache(send, 0x18);
    sceSifWriteBackDCache(&_sceCd_Read_cur_pos, 4);
    if (SCE_CD_debug > 0) scePrintf(D_003C02A0);
    sceCdCbfunc_num = 1;
    _sceCd_c_cb_sem = 1;
    if (sceSifCallRpc(_sceCd_cd_ncmd, 1, 1, send, 0x18, 0, 0, _sceCd_cd_read_intr, _sceCd_rd_intr_data) < 0) {
        sceCdCbfunc_num = 0;
        _sceCd_c_cb_sem = 0;
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    if (SCE_CD_debug > 0) scePrintf(D_003C02B8);
    return 1;
}
