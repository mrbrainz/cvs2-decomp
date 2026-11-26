typedef int s32;

s32 getDevice();                                    /* extern */

s32 cvFsIsExistDevice(void) {
    return getDevice() != 0;
}
