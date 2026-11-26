/* adxf_2EE5E8/ADXF_GetPtinfoSize */
typedef int s32;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

extern s32 adxf_ptinfo[];

s32 ADXF_GetPtinfoSize(s32 arg0) {
    return M2C_FIELD(adxf_ptinfo[arg0], s32 *, 4);
}
