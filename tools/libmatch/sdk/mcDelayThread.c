/* scemcinit/mcDelayThread */
typedef int s32;
typedef s32 M2C_UNK;

s32 GetThreadId();                                  /* extern */
M2C_UNK SetAlarm(s32, M2C_UNK *, s32);              /* extern */
M2C_UNK SleepThread();                              /* extern */
extern M2C_UNK mcHearAlarm;

void mcDelayThread(s32 arg0) {
    SetAlarm(arg0 & 0xFFFF, &mcHearAlarm, GetThreadId());
    SleepThread();
}
