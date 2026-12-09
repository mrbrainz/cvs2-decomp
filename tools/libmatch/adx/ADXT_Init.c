/* adxt_2F0540/ADXT_Init ee-gcc2.9-991111 -O2 */
typedef int s32;
extern void *memset(void *, int, unsigned int);
void ADXCRS_Init(void);
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);
void SJUNI_Init(void);
void SJRBF_Init(void);
void SJMEM_Init(void);
void ADXERR_Init(void);
void ADXSTM_Init(void);
void ADXSJD_Init(void);
void ADXF_Init(void);
void ADXRNA_Init(void);
void LSC_Init(void);
s32 SVM_SetCbSvr(s32 svr, s32 (*func)(void *), void *obj);
s32 ADXPS2_ExecServerEx(void *obj);
extern char adxt_obj[];
s32 adxt_init_cnt;
s32 adxt_vsync_svr_flag;
s32 adxt_svr_id;
s32 adxt_vsync_cnt;

void ADXT_Init(void) {
    if (adxt_init_cnt == 0) {
        ADXCRS_Init();
        ADXCRS_Lock();
        SJUNI_Init();
        SJRBF_Init();
        SJMEM_Init();
        ADXERR_Init();
        ADXSTM_Init();
        ADXSJD_Init();
        ADXF_Init();
        ADXRNA_Init();
        memset(adxt_obj, 0, 0x520);
        LSC_Init();
        if (adxt_vsync_svr_flag == 1) {
            adxt_svr_id = SVM_SetCbSvr(2, ADXPS2_ExecServerEx, 0);
        }
        adxt_vsync_cnt = 0;
        ADXCRS_Unlock();
    }
    adxt_init_cnt++;
}
