/* adxt_2F36B0/ADXT_CloseAllHandles */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK ADXT_DestroyAll();                          /* extern */

void ADXT_CloseAllHandles(void) {
    ADXT_DestroyAll();
}
