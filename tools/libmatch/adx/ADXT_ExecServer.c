/* adxt_2F36B0/ADXT_ExecServer ee-gcc2.9-991111 -O2 */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct SJ_OBJ *SJ;
typedef struct { void *fn[5]; void (*Reset)(SJ); void *fn18[3]; s32 (*GetNumData)(SJ, s32); } SJ_IF;
struct SJ_OBJ { SJ_IF *vtbl; };
typedef struct {
    s8 used; s8 stat; s8 pmode; s8 maxnch;
    void *sjd; void *stm; void *rna; SJ sjf; SJ sji; SJ sjo[2];
    char pad20[0x1C];
    s16 maxsct; s16 minsct; s16 outvol; s16 outpan[2];
    char pad46[6]; s32 trpnsmpl;
    char pad50[0x22]; s8 pause_flag; char pad73[0x15];
    s32 time_ofst; char pad8C[0xC]; s8 lnk98; char pad99[3]; s32 tvofst; s32 svcnt;
} ADXT_OBJ;
typedef ADXT_OBJ *ADXT;

void ADXCRS_Lock(void); void ADXCRS_Unlock(void); void cvFsExecServer(void); void ADXSJD_ExecServer(void); void ADXF_ExecServer(void);
void ADXSTM_ExecServer(void); void ADXT_ExecHndl(ADXT); void ADXRNA_ExecServer(void); void LSC_ExecServer(void);
extern ADXT_OBJ adxt_obj[8];
s32 adxt_svrcnt, adxt_svrcnt_adxf, adxt_svrcnt_adxstm, adxt_svrcnt_hndl, adxt_svrcnt_rna, adxt_svrcnt_sjd;
void ADXT_ExecServer(void) {
    s32 i; ADXT adxt;
    ADXCRS_Lock();
    cvFsExecServer();
    ADXSJD_ExecServer();
    adxt_svrcnt_sjd = 0;
    adxt_svrcnt_rna = 0;
    ADXF_ExecServer();
    adxt_svrcnt_adxf = 0;
    ADXSTM_ExecServer();
    adxt_svrcnt_adxstm = 0;
    for (i = 0; i < 8; i++) {
        adxt = &adxt_obj[i];
        if (adxt->used == 1) ADXT_ExecHndl(adxt);
    }
    ADXRNA_ExecServer();
    LSC_ExecServer();
    adxt_svrcnt_hndl = 0;
    adxt_svrcnt = 0;
    ADXCRS_Unlock();
}
