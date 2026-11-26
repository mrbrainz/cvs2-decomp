/* cvfscallusrerrfn/cvFsOptFn1 — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

typedef struct {
    char pad[0x60];
    s32 (*func)(void *obj);
} CvFsVtbl_cvFsOptFn1;

typedef struct {
    CvFsVtbl_cvFsOptFn1 *vtbl;
    void *obj;
} CvFsHn;

void cvFsError(const char *msg);
extern const char D_003D8F80[];
extern const char D_003D8FA0[];

s32 cvFsOptFn1(CvFsHn *hn) {
    s32 ret = 0;
    s32 (*func)(void *obj);

    if (hn == 0) {
        cvFsError(D_003D8F80);
        return 0;
    }
    func = hn->vtbl->func;
    if (func != 0) {
        ret = func(hn->obj);
    } else {
        cvFsError(D_003D8FA0);
    }
    return ret;
}
