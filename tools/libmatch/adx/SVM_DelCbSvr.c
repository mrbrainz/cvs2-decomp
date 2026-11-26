/* svm/SVM_DelCbSvr — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

typedef struct {
    void (*func)(void *obj);
    void *obj;
} SVM_CB;

extern const char D_003DA338[];
extern SVM_CB D_005524E0[][4];

void SVM_CallErr1(const char *errstr);
void SVM_Lock(void);
void SVM_Unlock(void);

void SVM_DelCbSvr(s32 type, s32 id) {
    if ((unsigned int)id >= 4) {
        SVM_CallErr1(D_003DA338);
    }
    SVM_Lock();
    D_005524E0[type][id].func = 0;
    D_005524E0[type][id].obj = 0;
    SVM_Unlock();
}
