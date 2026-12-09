/* scemcinit/mceIntrReadFixAlign ee-gcc2.9-991111 -O2 -G0 */
typedef struct {
    int size1;
    int size2;
    unsigned char *dst1;
    unsigned char *dst2;
    unsigned char buf1[64];
    unsigned char buf2[64];
} McAlignData;

void mceIntrReadFixAlign(void *arg) {
    McAlignData *p = (McAlignData *)((unsigned int)arg | 0x20000000);
    unsigned char *dst;
    int i;

    if (p->size1 != 0) {
        dst = p->dst1;
        for (i = 0; i < p->size1; i++) {
            *dst++ = p->buf1[i];
        }
    }
    if (p->size2 != 0) {
        dst = p->dst2;
        for (i = 0; i < p->size2; i++) {
            *dst++ = p->buf2[i];
        }
    }
}
