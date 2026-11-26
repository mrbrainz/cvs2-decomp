/* cvfscallusrerrfn/cvFsOptFn2 — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

typedef struct {
    char pad[0x64];
    s32 (*func)(void *obj);
} CvFsVtbl_cvFsOptFn2;

typedef struct {
    CvFsVtbl_cvFsOptFn2 *vtbl;
    void *obj;
} CvFsHn;

void cvFsError(const char *msg);
extern const char D_003D8FC0[];
extern const char D_003D8FE0[];

s32 cvFsOptFn2(CvFsHn *hn) {
    s32 ret = 0;
    s32 (*func)(void *obj);

    if (hn == 0) {
        cvFsError(D_003D8FC0);
        return 0;
    }
    func = hn->vtbl->func;
    if (func != 0) {
        ret = func(hn->obj);
    } else {
        cvFsError(D_003D8FE0);
    }
    return ret;
}
