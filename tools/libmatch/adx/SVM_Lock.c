/* svm/SVM_Lock — ee-gcc2.9-991111 -O2 */
void (*D_003F2658)(void *);
void *volatile D_003F265C;

void SVM_Lock(void) {
    if (D_003F2658 != 0) {
        D_003F2658(D_003F265C);
    }
}
