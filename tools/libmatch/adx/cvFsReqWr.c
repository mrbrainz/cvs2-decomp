/* cvfscallusrerrfn/cvFsReqWr — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

typedef struct {
    char pad[0x24];
    s32 (*func)(void *obj);
} CvFsVtbl_cvFsReqWr;

typedef struct {
    CvFsVtbl_cvFsReqWr *vtbl;
    void *obj;
} CvFsHn;

void cvFsError(const char *msg);
extern const char D_003D8928[];
extern const char D_003D8948[];

s32 cvFsReqWr(CvFsHn *hn) {
    s32 ret = 0;
    s32 (*func)(void *obj);

    if (hn == 0) {
        cvFsError(D_003D8928);
        return 0;
    }
    func = hn->vtbl->func;
    if (func != 0) {
        ret = func(hn->obj);
    } else {
        cvFsError(D_003D8948);
    }
    return ret;
}
