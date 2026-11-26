/* supplement/_InitSys */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK InitAlarm();                                /* extern */
M2C_UNK InitThread();                               /* extern */
M2C_UNK supplement_crt0();                          /* extern */

void _InitSys(void) {
    supplement_crt0();
    InitAlarm();
    InitThread();
}
