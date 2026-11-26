/* svm/SVM_SetCbLock — ee-gcc2.9-991111 -O2 */
void (*volatile D_003F2658)(void *);
void *volatile D_003F265C;

void SVM_SetCbLock(void (*fn)(void *), void *obj) {
    D_003F2658 = fn;
    D_003F265C = obj;
}
