typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK SRD_WaitComplete();                         /* extern */

s32 htci_wait_by_fd(void) {
    SRD_WaitComplete();
    return 0;
}
