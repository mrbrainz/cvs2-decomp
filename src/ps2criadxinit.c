#include "common.h"
#include "plw.h"
#include "m2c.h"

typedef struct {
    u8 *dname;
    s32 unk_04[4];
} DvdFsPrm;
typedef struct {
    u8 *flname;
    s32 max_fnum;
    s32 buf;
    s32 bufsize;
} FcachePrm;
extern DvdFsPrm dv_sprm;
extern FcachePrm dv_fcprm;
extern s8 anon_22[];
extern s8 anon_23[];
extern u8 anon_24[];
extern s8 anon_25[];
extern u8 anon_26[];
s32 ADXM_SetupThrd(void *);
s32 ADXPS2_LoadFcacheDvd(FcachePrm *);
s32 ADXPS2_SetupDvdFs(DvdFsPrm *);
s32 ADXPS2_SetupHostFs(void *);
s32 flAllocMemory(s32);
s32 ps2CriadxInit(void);
s32 ps2CriadxInit(void) {
    printf(anon_22);
    ADXPS2_SetupHostFs(0);
    printf(anon_23);
    memset(&dv_sprm, 0, sizeof(dv_sprm));
    dv_sprm.dname = anon_24;
    ADXPS2_SetupDvdFs(&dv_sprm);
    printf(anon_25);
    memset(&dv_fcprm, 0, sizeof(dv_fcprm));
    dv_fcprm.flname = anon_26;
    dv_fcprm.max_fnum = 0x20;
    dv_fcprm.bufsize = (dv_fcprm.max_fnum + 1) * 0x28 + 0x140;
    dv_fcprm.buf = flAllocMemory(dv_fcprm.bufsize);
    ADXPS2_LoadFcacheDvd(&dv_fcprm);
    ADXM_SetupThrd(0);
    return 1;
}
