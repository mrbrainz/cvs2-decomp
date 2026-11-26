/* sjmem/SJMEM_PutChunk */
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

M2C_UNK SJCRS_Lock();                               /* extern */
M2C_UNK SJCRS_Unlock();                             /* extern */

void SJMEM_PutChunk(void *arg0, s32 arg1, void *arg2) {
    M2C_UNK (*temp_v0)(s32, M2C_UNK);

    if (M2C_FIELD(arg2, s32 *, 4) > 0) {
        if (M2C_FIELD(arg2, s32 *, 0) != 0) {
            SJCRS_Lock();
            if (arg1 != 0) {
                if (arg1 != 1) {
                    temp_v0 = M2C_FIELD(arg0, M2C_UNK (**)(s32, M2C_UNK), 0x1C);
                    M2C_FIELD(arg2, s32 *, 4) = 0;
                    M2C_FIELD(arg2, s32 *, 0) = 0;
                    if (temp_v0 != NULL) {
                        temp_v0(M2C_FIELD(arg0, s32 *, 0x20), -3);
                    }
                }
            }
            SJCRS_Unlock();
        }
    }
}
