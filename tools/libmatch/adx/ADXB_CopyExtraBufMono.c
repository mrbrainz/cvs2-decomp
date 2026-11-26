typedef short s16;
typedef int s32;

void memcpy2(void *dst, const void *src, s32 nwords);

void ADXB_CopyExtraBufMono(s16 *buf, s32 offset, s32 unused, s32 len) {
    memcpy2(buf, buf + offset, len);
}
