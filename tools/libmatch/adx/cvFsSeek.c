/* cvfscallusrerrfn/cvFsSeek — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

typedef struct {
    char pad[0x18];
    s32 (*func)(void *obj);
} CvFsVtbl_cvFsSeek;

typedef struct {
    CvFsVtbl_cvFsSeek *vtbl;
    void *obj;
} CvFsHn;

void cvFsError(const char *msg);
extern const char D_003D88B8[];
extern const char D_003D88D8[];

s32 cvFsSeek(CvFsHn *hn) {
    s32 ret;
    s32 (*func)(void *obj);

    if (hn == 0) {
        cvFsError(D_003D88B8);
        return 0;
    }
    func = hn->vtbl->func;
    if (func != 0) {
        ret = func(hn->obj);
    } else {
        ret = 0;
        cvFsError(D_003D88D8);
    }
    return ret;
}
