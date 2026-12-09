/* adxb_2EBC28/ADXB_CopyExtraBufSte ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
typedef short s16;
void memcpy2(void *dst, const void *src, s32 nwords);

void ADXB_CopyExtraBufSte(s16 *buf, s32 offset, s32 dist, s32 len) {
    memcpy2(buf, buf + offset, len);
    memcpy2(buf + dist, buf + (dist + offset), len);
}
