/* svm/SVM_ItoA2 ee-gcc2.9-991111 -O2 -G0 */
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
extern void SVM_ItoA(long val, char *buf, long len);
extern const char D_003F1B20[];
void SVM_ItoA2(long val1, long val2, char *buf, long len)
{
    SVM_ItoA(val1, buf, len);
    strncat(buf, D_003F1B20, (u32)len - strlen(buf) - 1);
    SVM_ItoA(val2, buf + strlen(buf), sizeof(buf) - strlen(buf));
}
