/* svm/SVM_SetCbUnlock — ee-gcc2.9-991111 -O2 */
void (*volatile D_003F2660)(void *);
void *volatile D_003F2664;

void SVM_SetCbUnlock(void (*fn)(void *), void *obj) {
    D_003F2660 = fn;
    D_003F2664 = obj;
}
