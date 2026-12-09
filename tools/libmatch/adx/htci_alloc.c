/* htci_2FA770/htci_alloc ee-gcc2.9-991111 -O2 -G0 */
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

HTCI htci_alloc(void)
{
    HTCI p = htg_ci_obj, ret = 0;

    do {
        if (p->used == 0)
            ret = p;
        p++;
    } while ((int)p < (int)&htg_ci_obj[13]);
    return ret;
}
