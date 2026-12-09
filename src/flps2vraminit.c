#include "common.h"
#include "plw.h"
#include "m2c.h"

extern M2C_UNK *flVramList;
#include "common.h"
#include "plw.h"
extern u8 flVramControl[];
extern s32 flVramNum;

void flPS2VramInit(void) {
    s32 var_s0;
    u8 *var_s1;

    var_s1 = flVramControl;
    flVramNum = 0;
    flVramList = 0;
    var_s0 = 0;
    do {
        plMemset(var_s1, 0, 0x18);
        var_s0 += 1;
        var_s1 += 0x18;
    } while (var_s0 < 0x200);
}

typedef struct FLTEXWORK {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08[2];
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s32 unk_14[11];
} FLTEXWORK;
typedef struct FLVRAMWORK {
    /* 0x00 */ struct FLVRAMWORK *unk_00;
    /* 0x04 */ struct FLVRAMWORK *unk_04;
    /* 0x08 */ FLTEXWORK *unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
} FLVRAMWORK;
FLVRAMWORK *flPS2PullVramWork(void);
FLVRAMWORK *flPS2PullVramWork(void) {
    s32 i;
    FLVRAMWORK *work;

    work = (FLVRAMWORK *)flVramControl;
    for (i = 0; i < 0x200; i++, work++) {
        if (work->unk_14 == 0) {
            flVramNum++;
            return (FLVRAMWORK *)&flVramControl[i * 0x18];
        }
    }
    return 0;
}

M2C_UNK flPS2PushVramWork(s32 arg0);
M2C_UNK flPS2PushVramWork(s32 arg0) {
    M2C_UNK *prev;
    M2C_UNK *next;

    prev = (M2C_UNK *)((M2C_UNK *)arg0)[0];
    next = (M2C_UNK *)((M2C_UNK *)arg0)[1];
    if (prev != 0) {
        prev[1] = (s32)next;
    } else {
        flVramList = next;
    }
    if (next != 0) {
        next[0] = (s32)prev;
    }
    plMemset((void *)arg0, 0, 0x18);
    flVramNum -= 1;
}

extern M2C_UNK *flVramList;
void flPS2ChainVramWork(M2C_UNK *arg0, M2C_UNK *arg1);
void flPS2ChainVramWork(M2C_UNK *arg0, M2C_UNK *arg1) {
    M2C_UNK *var_v1;

    var_v1 = 0;
    if (arg0 != 0) {
        var_v1 = M2C_FIELD(arg0, M2C_UNK **, 4);
        M2C_FIELD(arg0, M2C_UNK **, 4) = arg1;
    } else {
        flVramList = arg1;
    }
    M2C_FIELD(arg1, M2C_UNK **, 0) = arg0;
    M2C_FIELD(arg1, M2C_UNK **, 4) = var_v1;
    if (var_v1 != 0) {
        *var_v1 = (s32) (arg1);
    }
}

s32 flPS2SearchVramList();
s32 flPS2SearchVramList(arg0)
s32 arg0;
{
    M2C_UNK *var_v0;

    var_v0 = flVramList;
    if (var_v0 != 0) {
        do {
            if (var_v0[2] == arg0) {
                return (s32)var_v0;
            }
            var_v0 = (M2C_UNK *)var_v0[1];
        } while (var_v0 != 0);
    }
    return 0;
}

typedef struct FLPS2STATE {
    /* 0x000 */ s32 unk_000[13];
    /* 0x034 */ u32 unk_034;
    /* 0x038 */ s32 unk_038[211];
    /* 0x384 */ s32 unk_384;
    /* 0x388 */ s32 unk_388;
    /* 0x38C */ s32 unk_38C[25];
    /* 0x3F0 */ u64 unk_3F0;
    /* 0x3F8 */ u64 unk_3F8;
} FLPS2STATE;
extern FLPS2STATE flPs2State;
FLVRAMWORK *flPS2PullVramWork(void);
s32 flPS2AddVramList(FLVRAMWORK *work, FLTEXWORK *tex);
s32 flPS2AddVramList(FLVRAMWORK *work, FLTEXWORK *tex) {
    FLVRAMWORK *add;
    s16 adrs;

    if (work == 0) {
        if (flVramList == 0) {
            if ((add = flPS2PullVramWork()) == 0) {
                return 0;
            }
            flPS2ChainVramWork((M2C_UNK *)work, (M2C_UNK *)add);
            adrs = flPs2State.unk_034;
        } else {
            if ((add = flPS2PullVramWork()) == 0) {
                return 0;
            }
            work = (FLVRAMWORK *)flVramList;
            flVramList = (M2C_UNK *)add;
            add->unk_04 = work->unk_04;
            flPS2ChainVramWork((M2C_UNK *)add, (M2C_UNK *)work);
            adrs = flPs2State.unk_034;
        }
    } else if (work->unk_04 == 0) {
        if ((add = flPS2PullVramWork()) == 0) {
            return 0;
        }
        flPS2ChainVramWork((M2C_UNK *)work, (M2C_UNK *)add);
        adrs = work->unk_14 + work->unk_16;
    } else {
        adrs = work->unk_04->unk_14 - (work->unk_14 + work->unk_16);
        if (adrs >= tex->unk_10) {
            if ((add = flPS2PullVramWork()) == 0) {
                return 0;
            }
            flPS2ChainVramWork((M2C_UNK *)work, (M2C_UNK *)add);
            adrs = work->unk_14 + work->unk_16;
        } else {
            return 0;
        }
    }
    tex->unk_12 = adrs;
    add->unk_08 = tex;
    add->unk_0C = tex->unk_04;
    add->unk_10 = tex->unk_00;
    add->unk_14 = adrs;
    add->unk_16 = tex->unk_10;
    return 1;
}

M2C_UNK flPS2PushVramWork(s32 arg0);
s32 flPS2RewriteVramList(FLVRAMWORK *work, FLTEXWORK *tex);
s32 flPS2RewriteVramList(FLVRAMWORK *work, FLTEXWORK *tex) {
    FLVRAMWORK *next;

    if (work == 0) {
        if ((work = flPS2PullVramWork()) == 0) {
            return 0;
        }
        flPS2ChainVramWork(0, (M2C_UNK *)work);
        work->unk_14 = flPs2State.unk_034;
    } else {
        if ((next = work->unk_04) != 0) {
            while (next->unk_14 - work->unk_14 < tex->unk_10) {
                flPS2PushVramWork((s32)next);
                if ((next = work->unk_04) == 0) {
                    break;
                }
            }
        }
    }
    tex->unk_12 = work->unk_14;
    work->unk_08 = tex;
    work->unk_0C = tex->unk_04;
    work->unk_10 = tex->unk_00;
    work->unk_16 = tex->unk_10;
    return 1;
}

s32 flPS2SearchVramList();
s32 flPS2DeleteVramList(void);
s32 flPS2DeleteVramList(void) {
    s32 temp_v0;

    temp_v0 = flPS2SearchVramList();
    if (temp_v0 != 0) {
        flPS2PushVramWork(temp_v0);
    }
    return 1;
}

extern FLTEXWORK flTexture[];
extern FLTEXWORK flPalette[];
FLVRAMWORK *flPS2SearchVramSpace(u32 size);
s32 flPS2GetVramFreeArea(u32 *list, s32 num);
s32 flPS2GetVramFreeArea(u32 *list, s32 num) {
    FLVRAMWORK *work;
    u32 handle;
    FLTEXWORK *tex;
    s32 i;

    for (i = 0; i < num; i++) {
        handle = *list++;
        if ((handle & 0xFFFF) != 0) {
            tex = &flTexture[(handle & 0xFFFF) - 1];
            if (flPS2SearchVramList(tex) == 0) {
                work = flPS2SearchVramSpace(tex->unk_10);
                if (work == (FLVRAMWORK *)-1) {
                    return 0;
                }
                if (flPS2AddVramList(work, tex) == 0) {
                    return 0;
                }
            }
        }
        if ((handle & 0xFFFF0000) >> 16 != 0) {
            tex = &flPalette[((handle & 0xFFFF0000) >> 16) - 1];
            if (flPS2SearchVramList(tex) == 0) {
                work = flPS2SearchVramSpace(tex->unk_10);
                if (work == (FLVRAMWORK *)-1) {
                    return 0;
                }
                if (flPS2AddVramList(work, tex) == 0) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

FLVRAMWORK *flPS2SearchVramSpace(u32 size) {
    FLVRAMWORK *work;
    FLVRAMWORK *next;
    s32 end;

    work = (FLVRAMWORK *)flVramList;
    if (work == 0) {
        return 0;
    }
    if (flPs2State.unk_034 < work->unk_14 && work->unk_14 - flPs2State.unk_034 >= size) {
        return 0;
    }
    while (1) {
        next = work->unk_04;
        if (next == 0) {
            end = work->unk_14 + work->unk_16;
            if (end >= 0x4000) {
                return (FLVRAMWORK *)-1;
            }
            if (size + end >= 0x4000) {
                return (FLVRAMWORK *)-1;
            }
            return work;
        }
        if (next->unk_14 - (work->unk_14 + work->unk_16) >= size) {
            return work;
        }
        work = next;
    }
}

FLVRAMWORK *flPS2SearchVramChange(FLTEXWORK *tex, u32 *list, s32 num);
FLVRAMWORK *flPS2SearchVramChange(FLTEXWORK *tex, u32 *list, s32 num) {
    FLVRAMWORK *top;
    s32 adrs;
    s32 size;
    s32 i;
    FLVRAMWORK *last;
    FLVRAMWORK *work;
    FLVRAMWORK *next;
    u32 handle;

    work = (FLVRAMWORK *)flVramList;
    if (work == 0) {
        return 0;
    }
    do {
        if (work->unk_10 == 1 || work->unk_10 == 4) {
            for (i = 0; i < num; i++) {
                handle = list[i];
                if ((handle & 0xFFFF) != 0 && &flTexture[(handle & 0xFFFF) - 1] == work->unk_08) {
                    goto skip;
                }
                if ((handle & 0xFFFF0000) >> 16 != 0 && &flPalette[((handle & 0xFFFF0000) >> 16) - 1] == work->unk_08) {
                    goto skip;
                }
            }
            next = work->unk_04;
            if (next == 0) {
                if (0x4000 - work->unk_14 < tex->unk_10) {
                    goto skip;
                }
                return work;
            }
            top = work;
            adrs = work->unk_14;
            size = tex->unk_10;
            while (next->unk_14 - adrs < size) {
                work = next;
                if (next->unk_10 != 1 && next->unk_10 != 4) {
                    goto skip;
                }
                for (i = 0; i < num; i++) {
                    handle = list[i];
                    if ((handle & 0xFFFF) != 0 && &flTexture[(handle & 0xFFFF) - 1] == next->unk_08) {
                        goto skip;
                    }
                    if ((handle & 0xFFFF0000) >> 16 != 0 && &flPalette[((handle & 0xFFFF0000) >> 16) - 1] == next->unk_08) {
                        goto skip;
                    }
                }
                if (next->unk_04 == 0) {
                    if (0x4000 - top->unk_14 < size) {
                        goto skip;
                    }
                    return top;
                }
                next = next->unk_04;
            }
            return top;
        }
skip:
        last = work;
        work = work->unk_04;
    } while (work != 0);
    if (0x4000 - (last->unk_14 + last->unk_16) >= tex->unk_10) {
        return (FLVRAMWORK *)1;
    }
    return (FLVRAMWORK *)-1;
}

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flInitialize);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", interrupt);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flFlip);

s32 flPS2GetSystemMemoryHandle(s32, s32);
void *flPS2GetSystemBuffAdrs(s32);
void flMemset(void *, s32, s32);
void sceGsSetDefLoadImage(void *, s16, s16, s16, s16, s16, s16, s16);
void FlushCache(s32);
void sceGsExecLoadImage(void *, void *);
s32 sceGsSyncPath(s32, u16);
void flPS2ReleaseSystemMemory(s32);
void flPS2VramFullClear(void);
void flPS2VramFullClear(void) {
    u8 image[0x60];
    s32 handle;
    void *buff;
    u32 i = 0;

    handle = flPS2GetSystemMemoryHandle(0x40000, 0);
    buff = flPS2GetSystemBuffAdrs(handle);
    flMemset(buff, 0, 0x40000);
    for (; i < 16; i++) {
        sceGsSetDefLoadImage(image, 0, 16, 0, 0, i * 64, 1024, 64);
        FlushCache(0);
        sceGsExecLoadImage(image, buff);
        sceGsSyncPath(0, 0);
    }
    flPS2ReleaseSystemMemory(handle);
}

s32 vsprintf(char *, char *, char *);
s32 flFileWrite(char *, void *, s32);
s32 flFileAppend(char *, void *, s32);
extern s32 bflLogOutFirst__197;
extern char anon_204[];
extern char anon_205[];
s32 flLogOut(char *fmt, ...);
s32 flLogOut(char *fmt, ...) {
    char buf[0x800];
    char *ap;
    char *end;

    ap = (char *)__builtin_next_arg(fmt) - ((__builtin_args_info(2) >= 8) ? 0 : ((8 - __builtin_args_info(2)) << 3));
    vsprintf(buf, fmt, ap);
    end = &buf[strlen(buf)];
    end[0] = '\r';
    end[1] = '\n';
    end[2] = 0;
    if (bflLogOutFirst__197 != 0) {
        flFileWrite(anon_204, anon_205, strlen(anon_205));
        bflLogOutFirst__197 = 0;
    }
    flFileAppend(anon_204, buf, strlen(buf));
    return 1;
}

extern u64 flClear_prim__213[];
extern s32 flWidth;
extern s32 flHeight;
extern FLPS2STATE flPs2State;
void flpsAddQueue(void *);
s32 flClear(s32 mode, u32 color);
s32 flClear(s32 mode, u32 color) {
    switch (mode) {
    case 0:
        flClear_prim__213[4] = 0x3200F;
        break;
    case 1:
        flClear_prim__213[4] = 0x30003;
        break;
    default:
        return 0;
    }
    flClear_prim__213[8] = ((color >> 16) & 0xFF) | ((u64)((color >> 8) & 0xFF) << 8) | ((u64)(color & 0xFF) << 16) | ((u64)1 << 32);
    flClear_prim__213[10] = (flPs2State.unk_384 << 4) | ((u64)(flPs2State.unk_388 << 4) << 16);
    flClear_prim__213[12] = ((flPs2State.unk_384 + flWidth) << 4) | ((u64)((flPs2State.unk_388 + flHeight) << 4) << 16);
    flClear_prim__213[14] = flPs2State.unk_3F0;
    flpsAddQueue(flClear_prim__213);
    return 0;
}
