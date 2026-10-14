typedef int s32;
typedef struct { s32 a; s32 len; } KB;
extern KB kana_buf[];
s32 count_byte_kana_buf(s32 idx, s32 n) {
    s32 sum = 0;
    KB *p = kana_buf + idx;
    while (n > 0) {
        sum += p->len;
        p++;
        n--;
    }
    return sum;
}
