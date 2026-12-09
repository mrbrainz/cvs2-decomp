/* cvfscallusrerrfn/cvFsGetMaxByteRate — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
typedef struct { char pad[0x4C]; s32 (*func)(void *obj); } CvFsVtbl;
typedef struct { CvFsVtbl *vtbl; void *obj; } CvFsHn;
void cvFsError(const char *msg);
extern const char D_003D8D50[];
extern const char D_003D8D78[];
s32 cvFsGetMaxByteRate(CvFsHn *hn) {
    s32 (*func)(void *obj);
    s32 ret;
    if (hn == 0) { cvFsError(D_003D8D50); return 0; }
    func = hn->vtbl->func;
    if (func != 0) { ret = func(hn->obj); } else { cvFsError(D_003D8D78); ret = 0; }
    return ret;
}
