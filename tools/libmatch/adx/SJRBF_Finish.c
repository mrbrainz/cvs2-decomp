/* sjrbf/SJRBF_Finish — ee-gcc2.9-991111 -O2 */
extern void *memset(void *, int, unsigned int);
extern char sjrbf_obj[];
int sjrbf_init_cnt;

void SJRBF_Finish(void) {
    if (--sjrbf_init_cnt == 0) {
        memset(sjrbf_obj, 0, 0xC00);
    }
}
