/* svm/SVM_ItoA ee-gcc2.9-991111 -O2 -G0 */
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
extern char D_005524C0[32];
void SVM_ItoA(long val, char *buf, long len)
{
    long i, n;

    for (i = 0; i < 32; i++) {
        buf[i] = val % 10;
        val /= 10;
        if (val == 0) {
            buf[i] = 0;
            break;
        }
    }
    n = strlen(D_005524C0);
    if (n >= len - 1) n = len - 1;
    for (i = 0; i < n; i++) buf[i] = D_005524C0[n - 1 - i];
    buf[i] = 0;
}
