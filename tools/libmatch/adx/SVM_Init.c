/* svm/SVM_Init ee-gcc2.9-991111 -O2 */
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
extern s32 svm_svr_exec_flag[7];
extern s32 svm_exec_cnt[7];
s32 svm_init_level;
SVM_CB D_003F2658;
SVM_CB D_003F2660;
void SVM_Init(void)
{
    s32 i;
    s32 *cnt;

    if (svm_init_level == 0) {
        memset(svm_svr_exec_flag, 0, sizeof(svm_svr_exec_flag));
        memset(&D_003F2658, 0, sizeof(D_003F2658));
        memset(&D_003F2660, 0, sizeof(D_003F2660));
        cnt = svm_exec_cnt;
        for (i = 0; i < 4; i++) *cnt++ = 0;
    }
    svm_init_level++;
}
