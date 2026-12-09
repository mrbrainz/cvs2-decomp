/* adx_2EDA88/ADX_DecodeSteFloat ee-gcc2.9-991111-01 -O2 */
typedef short s16; typedef int s32;
s32 ADX_DecodeSteFloatAsSte(void *ibuf, s32 nblk, s16 *obuf_l, s16 *dly_l, s16 *obuf_r, s16 *dly_r, s16 k0, s16 k1);
s32 ADX_DecodeSteFloatAsMono(void *ibuf, s32 nblk, s16 *obuf_l, s16 *dly_l, s16 *obuf_r, s16 *dly_r, s16 k0, s16 k1);
s32 adx_decode_output_mono_flag;

s32 ADX_DecodeSteFloat(void *ibuf, s32 nblk, s16 *obuf_l, s16 *dly_l, s16 *obuf_r, s16 *dly_r, s16 k0, s16 k1) {
    s32 ret;

    if (adx_decode_output_mono_flag == 0) {
        ret = ADX_DecodeSteFloatAsSte(ibuf, nblk, obuf_l, dly_l, obuf_r, dly_r, k0, k1);
    } else {
        ret = ADX_DecodeSteFloatAsMono(ibuf, nblk, obuf_l, dly_l, obuf_r, dly_r, k0, k1);
    }
    return ret;
}
