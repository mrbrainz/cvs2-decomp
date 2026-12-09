/* adxf_2EE470/ADXF_Init ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
extern void *memset(void *, int, unsigned int);
extern const char *volatile adxf_build;
extern char adxf_obj[];
extern char adxf_ptinfo[];
extern char adxf_cmd_hstry[];
extern char adxf_cmd_ncall[];
extern s32 adxf_init_cnt;
extern s32 adxf_hstry_no;
extern s32 adxf_ocbi_fg;
extern s32 adxf_flno;
extern void *adxf_ldptnw_hn;
extern s32 adxf_ldptnw_ptid;
void ADXF_CloseAll(void);

void ADXF_Init(void) {
    adxf_build;
    if (adxf_init_cnt == 0) {
        memset(adxf_obj, 0, 0x1380);
        memset(adxf_ptinfo, 0, 0x400);
        memset(adxf_cmd_hstry, 0xFF, 0x1000);
        memset(adxf_cmd_ncall, 0, 0x20);
        adxf_hstry_no = 0;
        adxf_ocbi_fg = 0;
        adxf_flno = 0;
        adxf_ldptnw_hn = 0;
        adxf_ldptnw_ptid = -1;
    }
    adxf_init_cnt++;
}
