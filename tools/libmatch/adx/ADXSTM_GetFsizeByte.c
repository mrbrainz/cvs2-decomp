/* adxstm/ADXSTM_GetFsizeByte */
typedef int s32;

s32 cvFsGetFileSize();                              /* extern */

s32 ADXSTM_GetFsizeByte(s32 unused_arg0, s32 *arg1) {
    *arg1 = cvFsGetFileSize();
    return 1;
}
