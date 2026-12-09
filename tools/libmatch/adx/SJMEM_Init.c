/* sjmem/SJMEM_Init ee-gcc2.9-991111 -O2 */
extern void *memset(void *, int, unsigned int);
extern char sjmem_obj[];
int sjmem_init_cnt;
void SJMEM_Init(void) {
    if (sjmem_init_cnt == 0) {
        memset(sjmem_obj, 0, 0x480);
    }
    sjmem_init_cnt++;
}
