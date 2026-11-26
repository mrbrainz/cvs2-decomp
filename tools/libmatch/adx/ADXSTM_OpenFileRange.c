/* adxstm/ADXSTM_OpenFileRange — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

void *ADXSTM_OpenFileRangeExRt(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);

void *ADXSTM_OpenFileRange(s32 a0, s32 a2, s32 a3, s32 a4) {
    return ADXSTM_OpenFileRangeExRt(a0, 0, a2, a3, a4);
}
