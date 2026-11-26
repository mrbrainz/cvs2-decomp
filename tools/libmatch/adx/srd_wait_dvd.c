/* srd/srd_wait_dvd */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK sceCdSync(M2C_UNK);                         /* extern */

void srd_wait_dvd(void) {
    sceCdSync(0);
}
