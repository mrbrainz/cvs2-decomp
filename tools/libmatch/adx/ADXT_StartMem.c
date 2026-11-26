typedef int s32;

void ADXT_StartMem2(void *adxt, void *adxdata, s32 datalen);

void ADXT_StartMem(void *adxt, void *adxdata) {
    ADXT_StartMem2(adxt, adxdata, 0x40000000);
}
