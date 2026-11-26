/* sjuni/SJUNI_Finish — ee-gcc2.9-991111 -O2 */
extern void *memset(void *, int, unsigned int);
extern char sjuni_obj[];
int sjuni_init_cnt;

void SJUNI_Finish(void) {
    if (--sjuni_init_cnt == 0) {
        memset(sjuni_obj, 0, 0xC00);
    }
}
