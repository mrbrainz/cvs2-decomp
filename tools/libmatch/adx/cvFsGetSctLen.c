/* cvfscallusrerrfn/cvFsGetSctLen — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

typedef struct {
    char pad[0x30];
    s32 (*func)(void *obj);
} CvFsVtbl_cvFsGetSctLen;

typedef struct {
    CvFsVtbl_cvFsGetSctLen *vtbl;
    void *obj;
} CvFsHn;

void cvFsError(const char *msg);
extern const char D_003D8B60[];
extern const char D_003D8B80[];

s32 cvFsGetSctLen(CvFsHn *hn) {
    s32 ret = 0;
    s32 (*func)(void *obj);

    if (hn == 0) {
        cvFsError(D_003D8B60);
        return 0;
    }
    func = hn->vtbl->func;
    if (func != 0) {
        ret = func(hn->obj);
    } else {
        cvFsError(D_003D8B80);
    }
    return ret;
}
