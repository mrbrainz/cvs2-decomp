/* svm/SVM_SetCbSvrId ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
typedef unsigned int u32;
typedef struct {
    s32 (*func)(void *obj);
    void *obj;
} SVM_CB;
extern SVM_CB D_005524E0[][4];
extern void SVM_Lock(void);
extern void SVM_Unlock(void);
extern void SVM_CallErr1(const char *msg);
extern void *memset(void *d, int c, u32 n);
extern u32 strlen(const char *s);
extern char *strncat(char *d, const char *s, u32 n);
void SVM_SetCbSvrId(s32 svtype, s32 id, s32 (*func)(void *obj), void *obj)
{
    SVM_CB *cb;

    if ((u32)id >= 4) SVM_CallErr1("1071201:SVM_SetCbSvrId:illegal id");
    if (svtype < 0 || id >= 7) SVM_CallErr1("1071202:SVM_SetCbSvrId:illegal svtype");
    SVM_Lock();
    cb = &D_005524E0[svtype][id];
    cb->func = func;
    cb->obj = obj;
    SVM_Unlock();
}
