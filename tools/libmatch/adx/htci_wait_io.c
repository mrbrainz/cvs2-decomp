/* htci_2FA770/htci_wait_io */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK SRD_WaitComplete();                         /* extern */

void htci_wait_io(void) {
    SRD_WaitComplete();
}
