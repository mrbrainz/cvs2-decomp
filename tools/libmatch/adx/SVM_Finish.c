/* svm/SVM_Finish — ee-gcc2.9-991111 -O2 */
typedef int s32;

extern s32 svm_init_level;

void SVM_Finish(void) {
    svm_init_level -= 1;
}
