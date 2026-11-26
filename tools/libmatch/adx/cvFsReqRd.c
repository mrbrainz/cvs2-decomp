/* cvfscallusrerrfn/cvFsReqRd — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

typedef struct {
    char pad[0x20];
    s32 (*func)(void *obj);
} CvFsVtbl_cvFsReqRd;

typedef struct {
    CvFsVtbl_cvFsReqRd *vtbl;
    void *obj;
} CvFsHn;

void cvFsError(const char *msg);
extern const char D_003D88F0[];
extern const char D_003D8910[];

s32 cvFsReqRd(CvFsHn *hn) {
    s32 ret;
    s32 (*func)(void *obj);

    if (hn == 0) {
        cvFsError(D_003D88F0);
        return 0;
    }
    func = hn->vtbl->func;
    if (func != 0) {
        ret = func(hn->obj);
    } else {
        ret = 0;
        cvFsError(D_003D8910);
    }
    return ret;
}
