/* cvfscallusrerrfn/cvFsTell — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

typedef struct {
    char pad[0x1C];
    s32 (*func)(void *obj);
} CvFsVtbl_cvFsTell;

typedef struct {
    CvFsVtbl_cvFsTell *vtbl;
    void *obj;
} CvFsHn;

void cvFsError(const char *msg);
extern const char D_003D8880[];
extern const char D_003D88A0[];

s32 cvFsTell(CvFsHn *hn) {
    s32 ret;
    s32 (*func)(void *obj);

    if (hn == 0) {
        cvFsError(D_003D8880);
        return 0;
    }
    func = hn->vtbl->func;
    if (func != 0) {
        ret = func(hn->obj);
    } else {
        ret = 0;
        cvFsError(D_003D88A0);
    }
    return ret;
}
