/* htci_2FA770/htCiSeek ee-gcc2.9-991111 -O2 -G0 */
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
extern const char D_003D9A28[];

int htCiSeek(HTCI ci, int ofst, int whence)
{
    if (ci == 0) {
        htci_call_errfn(0, D_003D9A28);
        return 0;
    }
    if (whence == 0)
        ci->pos = ofst;
    else if (whence == 2)
        ci->pos = ci->fsct + ofst;
    else if (whence == 1)
        ci->pos = ci->pos + ofst;
    ci->pos = (ci->pos < ci->fsct) ? ci->pos : ci->fsct;
    ci->pos = (ci->pos < 0) ? 0 : ci->pos;
    return ci->pos;
}
