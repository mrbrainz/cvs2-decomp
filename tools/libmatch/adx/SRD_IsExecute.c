typedef int s32;

extern volatile s32 SRD_enter_fg;

s32 SRD_IsExecute(void) {
    return SRD_enter_fg;
}
