/* svm/SVM_GotoSvrBorder — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

typedef struct {
    void (*func)(void *obj);
    void *obj;
} SVM_CB;

extern SVM_CB D_005525C0[];

void SVM_GotoSvrBorder(s32 type) {
    if (D_005525C0[type].func != 0) {
        D_005525C0[type].func(D_005525C0[type].obj);
    }
}
