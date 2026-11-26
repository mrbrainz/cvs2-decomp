/* svm/SVM_Unlock — ee-gcc2.9-991111 -O2 */
void (*D_003F2660)(void *);
void *volatile D_003F2664;

void SVM_Unlock(void) {
    if (D_003F2660 != 0) {
        D_003F2660(D_003F2664);
    }
}
