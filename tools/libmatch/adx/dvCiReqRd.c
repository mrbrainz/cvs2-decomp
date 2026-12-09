/* dvci_2F9568/dvCiReqRd ee-gcc2.9-991111 -O2 -G0 */
typedef struct { unsigned int lsn; unsigned int size; char name[16]; unsigned char date[8]; unsigned int flag; } sceCdlFILE;
typedef struct { unsigned char trycount, spindlctrl, datapattern, pad; } sceCdRMode;
typedef struct {
    signed char used;
    signed char cached;
    signed char stat;
    signed char pad3;
    int fsize;
    int fsct;
    int ofst;
    int rdsct;
    void *buf;
    sceCdlFILE fp;
    sceCdRMode rmode;
} DVCI_OBJ;
typedef DVCI_OBJ *DVCI;
void dvci_call_errfn(void *, const char *);
int dvci_is_exec_hn(void);
int sceCdSync(int);
void dvCiExecServer(void);
void InvalidDCache(void *, void *);
int SRD_ReqRdDvd(int, int, void *, sceCdRMode *);
void rdmode_wait(void);
extern sceCdRMode dvg_ci_cdrmode;
extern const char D_003D9668[], D_003D9680[], D_003D96A0[];

int dvCiReqRd(DVCI ci, int nsct, void *buf)
{
    int lsn;

    if (ci == 0) {
        dvci_call_errfn(0, D_003D9668);
        return 0;
    }
    if (nsct < 0) {
        dvci_call_errfn(ci, D_003D9680);
        return 0;
    }
    if (buf == 0) {
        dvci_call_errfn(ci, D_003D96A0);
        return 0;
    }
    if (ci->stat == 2) {
        return 0;
    }
    if (nsct == 0) {
        ci->stat = 1;
        return 0;
    }
    if (dvci_is_exec_hn() == 1) {
        return 0;
    }
    ci->buf = buf;
    ci->rdsct = (nsct < ci->fsct - ci->ofst) ? nsct : ci->fsct - ci->ofst;
    ci->rmode.trycount = dvg_ci_cdrmode.trycount;
    ci->rmode.spindlctrl = dvg_ci_cdrmode.spindlctrl;
    ci->rmode.datapattern = dvg_ci_cdrmode.datapattern;
    if (sceCdSync(1) == 1) {
        return 0;
    }
    dvCiExecServer();
    lsn = ci->fp.lsn + ci->ofst;
    InvalidDCache(ci->buf, (char *)ci->buf + (ci->rdsct << 11) - 1);
    if (SRD_ReqRdDvd(lsn, ci->rdsct, ci->buf, &ci->rmode) == 0) {
        return 0;
    }
    rdmode_wait();
    ci->stat = 2;
    return ci->rdsct;
}
