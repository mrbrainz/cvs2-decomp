/* sjrmt/SJRMT_Init — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

void DTX_Init(void);
extern s32 sjrmt_init_cnt;

void SJRMT_Init(void) {
    if (sjrmt_init_cnt == 0) {
        DTX_Init();
    }
    sjrmt_init_cnt++;
}
