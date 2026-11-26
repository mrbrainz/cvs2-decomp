/* sjx/SJX_Finish — ee-gcc2.9-991111 -O2 */
typedef int s32;

extern s32 sjx_init_cnt;

void SJX_Finish(void) {
    sjx_init_cnt -= 1;
}
