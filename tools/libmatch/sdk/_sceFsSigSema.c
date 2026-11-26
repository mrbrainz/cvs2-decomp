/* scefs/_sceFsSigSema */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK SignalSema(s32);                            /* extern */
extern s32 _fs_semid;

void _sceFsSigSema(void) {
    SignalSema(_fs_semid);
}
