/* cvfscallusrerrfn/cvFsGetStat — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

typedef struct {
    char pad[0x2C];
    s32 (*func)(void *obj);
} CvFsVtbl_cvFsGetStat;

typedef struct {
    CvFsVtbl_cvFsGetStat *vtbl;
    void *obj;
} CvFsHn;

void cvFsError(const char *msg);
extern const char D_003D89A0[];
extern const char D_003D89C0[];

s32 cvFsGetStat(CvFsHn *hn) {
    s32 ret = 3;
    s32 (*func)(void *obj);

    if (hn == 0) {
        cvFsError(D_003D89A0);
        return 3;
    }
    func = hn->vtbl->func;
    if (func != 0) {
        ret = func(hn->obj);
    } else {
        cvFsError(D_003D89C0);
    }
    return ret;
}
