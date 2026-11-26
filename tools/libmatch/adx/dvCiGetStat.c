typedef signed char s8;
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

M2C_UNK dvci_call_errfn(M2C_UNK, M2C_UNK *);        /* extern */
extern char D_003D9668[];

s8 dvCiGetStat(void *arg0) {
    if (arg0 == NULL) {
        dvci_call_errfn(0, D_003D9668);
        return 0;
    }
    return M2C_FIELD(arg0, s8 *, 2);
}
