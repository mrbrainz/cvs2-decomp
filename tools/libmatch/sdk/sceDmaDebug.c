typedef int s32;

extern s32 sceDmaDebugMode;

s32 sceDmaDebug(s32 arg0) {
    s32 temp_v0;

    temp_v0 = sceDmaDebugMode;
    sceDmaDebugMode = arg0;
    return temp_v0;
}
