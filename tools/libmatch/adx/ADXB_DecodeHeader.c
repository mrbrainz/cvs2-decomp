typedef unsigned short u16;
typedef int s32;
typedef s32 M2C_UNK;

s32 ADXB_CheckAiff(u16 *);                          /* extern */
s32 ADXB_CheckAu(u16 *);                            /* extern */
s32 ADXB_CheckSpsd(u16 *);                          /* extern */
s32 ADXB_CheckWav(u16 *);                           /* extern */
s32 ADXB_DecodeHeaderAdx(s32);                      /* extern */
s32 ADXB_DecodeHeaderAiff(s32, u16 *, M2C_UNK);     /* extern */
s32 ADXB_DecodeHeaderAu(s32, u16 *, M2C_UNK);       /* extern */
s32 ADXB_DecodeHeaderSpsd(s32, u16 *, M2C_UNK);     /* extern */
s32 ADXB_DecodeHeaderWav(s32, u16 *, M2C_UNK);      /* extern */

s32 ADXB_DecodeHeader(s32 arg0, u16 *arg1, M2C_UNK arg2) {
    u16 temp_v0;

    temp_v0 = *arg1;
    if ((((temp_v0 >> 8) | (temp_v0 << 8)) & 0xFFFF) == 0x8000) {
        return ADXB_DecodeHeaderAdx(arg0);
    }
    if (ADXB_CheckSpsd(arg1) != 0) {
        return ADXB_DecodeHeaderSpsd(arg0, arg1, arg2);
    }
    if (ADXB_CheckWav(arg1) != 0) {
        return ADXB_DecodeHeaderWav(arg0, arg1, arg2);
    }
    if (ADXB_CheckAiff(arg1) != 0) {
        return ADXB_DecodeHeaderAiff(arg0, arg1, arg2);
    }
    if (ADXB_CheckAu(arg1) != 0) {
        return ADXB_DecodeHeaderAu(arg0, arg1, arg2);
    }
    return 0;
}
