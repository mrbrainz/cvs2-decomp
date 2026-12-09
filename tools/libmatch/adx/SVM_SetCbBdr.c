/* svm/SVM_SetCbBdr ee-gcc2.9-991111 -O2 -G0 */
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
extern SVM_CB D_005525C0[];
void SVM_SetCbBdr(s32 svtype, s32 (*func)(void *obj), void *obj)
{
    SVM_Lock();
    D_005525C0[svtype].func = func;
    D_005525C0[svtype].obj = obj;
    SVM_Unlock();
}
