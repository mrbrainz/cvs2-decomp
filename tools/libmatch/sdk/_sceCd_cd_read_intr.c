/* scecd/_sceCd_cd_read_intr ee-gcc2.9-991111 -O2 -G0 */
typedef struct {
    int size1, size2;
    unsigned char *dst1, *dst2;
    unsigned char buf1[64];
    unsigned char buf2[64];
} ReadIntrData;
extern volatile int sceCdCbfunc_num;
void _sceCd_cd_callback(volatile int *);

void _sceCd_cd_read_intr(void *data) {
    ReadIntrData *p = (ReadIntrData *)((unsigned int)data | 0x20000000);
    unsigned char *dst;
    int i;

    if (p->size1 > 0) {
        dst = p->dst1;
        for (i = 0; i < p->size1; i++) dst[i] = p->buf1[i];
    }
    if (p->size2 > 0) {
        dst = p->dst2;
        for (i = 0; i < p->size2; i++) dst[i] = p->buf2[i];
    }
    _sceCd_cd_callback(&sceCdCbfunc_num);
}
