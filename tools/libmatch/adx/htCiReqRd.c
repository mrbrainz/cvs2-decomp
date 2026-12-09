/* htci_2FA770/htCiReqRd ee-gcc2.9-991111 -O2 -G0 */
typedef struct {
    signed char used;
    signed char cached;
    signed char stat;
    signed char phase;
    int unk4;
    int unk8;
    int fd;
    int fsize;
    int fsct;
    int pos;
    void *buf;
    int nsct;
} HTCI_OBJ;
typedef HTCI_OBJ *HTCI;
typedef struct {
    int fd;
    int size;
} FSTATE;
extern HTCI_OBJ htg_ci_obj[13];
void htci_call_errfn(void *, const char *);
int htci_is_exec_hn(void);
int SRD_GetStat(void);
int htci_is_all_excute(void);
extern const char D_003D9A28[];
extern const char D_003D9A40[];
extern const char D_003D9A60[];

int htCiReqRd(HTCI ci, int nsct, void *buf)
{
    int rest;

    if (ci == 0) {
        htci_call_errfn(0, D_003D9A28);
        return 0;
    }
    if (nsct < 0) {
        htci_call_errfn(ci, D_003D9A40);
        return 0;
    }
    if (buf == 0) {
        htci_call_errfn(ci, D_003D9A60);
        return 0;
    }
    if (htci_is_exec_hn() == 1)
        return 0;
    if (SRD_GetStat() == 2)
        return 0;
    if (htci_is_all_excute() == 0)
        return 0;
    if (ci->stat != 0 && ci->stat != 1)
        return 0;
    if (nsct == 0) {
        ci->stat = 1;
        return 0;
    }
    rest = ci->fsct - ci->pos;
    ci->nsct = (nsct < rest) ? nsct : rest;
    ci->buf = buf;
    ci->phase = 0;
    ci->unk8 = 0;
    ci->stat = 2;
    return ci->nsct;
}
