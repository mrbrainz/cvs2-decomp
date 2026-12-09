/* adxb_2EBC28/ADXB_GetOutBps ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
typedef short s16;
typedef struct {
    char pad00[0xA8];
    s16 format;
    s16 outfmt;
} ADXB_OBJ;

s32 ADXB_GetOutBps(ADXB_OBJ *adxb) {
    if (adxb->format == 0) {
        return 16;
    }
    if (adxb->format == 2) {
        if (adxb->outfmt == 2) {
            return 4;
        }
        if (adxb->outfmt == 1) {
            return 8;
        }
        return 16;
    }
    if (adxb->format == 1) {
        if (adxb->outfmt == 2) {
            return 4;
        }
        return 16;
    }
    return 16;
}
