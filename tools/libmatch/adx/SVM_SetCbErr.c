/* svm/SVM_SetCbErr — ee-gcc2.9-991111 -O2 */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK SVM_Lock();                                 /* extern */
M2C_UNK SVM_Unlock();                               /* extern */
s32 D_003F2668;
s32 D_003F266C;

void SVM_SetCbErr(s32 arg0, s32 arg1) {
    SVM_Lock();
    D_003F2668 = arg0;
    D_003F266C = arg1;
    SVM_Unlock();
}
