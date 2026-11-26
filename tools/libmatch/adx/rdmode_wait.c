/* dvci_2F9568/rdmode_wait */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK SRD_ExecServer();                           /* extern */

void rdmode_wait(void) {
    SRD_ExecServer();
}
