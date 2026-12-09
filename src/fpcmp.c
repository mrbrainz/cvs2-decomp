#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/fpcmp", fpsub);

INCLUDE_ASM("asm/nonmatchings/fpcmp", fpmul);

INCLUDE_ASM("asm/nonmatchings/fpcmp", fpdiv);

INCLUDE_ASM("asm/nonmatchings/fpcmp", __fpcmp_parts_f);

INCLUDE_ASM("asm/nonmatchings/fpcmp", fpcmp);

INCLUDE_ASM("asm/nonmatchings/fpcmp", sitofp);

INCLUDE_ASM("asm/nonmatchings/fpcmp", fptosi);

INCLUDE_ASM("asm/nonmatchings/fpcmp", fptoui);

INCLUDE_ASM("asm/nonmatchings/fpcmp", __negsf2);

INCLUDE_ASM("asm/nonmatchings/fpcmp", __make_fp);

INCLUDE_ASM("asm/nonmatchings/fpcmp", fptodp);

void *flPS2GetSystemBuffAdrs(s32);
typedef struct {
    s32 data;
    s32 cache;
    s32 tex;
    s32 pal;
} SeqSpHandleWork;
typedef struct {
    s32 len;
    s32 shift;
    s32 mask;
} PLCOLOR;
typedef struct {
    s32 desc;
    s32 width;
    s32 height;
    s32 pitch;
    void *ptr;
    s32 bitdepth;
    PLCOLOR r;
    PLCOLOR g;
    PLCOLOR b;
    PLCOLOR a;
} PLCONTEXT;
extern SeqSpHandleWork SeqSpHandle[16];
s32 flPS2GetSystemMemoryHandle(s32, s32);
void flMemcpy(void *, void *, s32);
s32 flCreateTextureHandle(PLCONTEXT *, s32);
u32 flCreatePaletteHandle(PLCONTEXT *, s32);
s32 flLockPalette(s32 *, u32, PLCONTEXT *, s32);
s32 flUnlockPalette(u32);
s32 flCreateSSHandle(u8 *data, s32 mode);
s32 flCreateSSHandle(u8 *data, s32 mode) {
    PLCONTEXT pal;
    PLCONTEXT tex;
    PLCONTEXT lock;
    s32 i;
    SeqSpHandleWork *work;
    s32 j;
    s32 mem;
    s32 size;
    s32 *head;
    s32 *cache;
    s32 *texh;
    u32 *palh;
    u32 c;
    s32 k;
    u16 *src;
    u32 *dst;

    work = SeqSpHandle;
    for (i = 0; i < 0x10; i++, work++) {
        if (work->data == 0) {
            head = (s32 *)(data + 0x14);
            size = *head;
            mem = flPS2GetSystemMemoryHandle(size, 1);
            flMemcpy(flPS2GetSystemBuffAdrs(mem), data, size);
            if (mode == 1) {
                work->cache = flPS2GetSystemMemoryHandle(0x900, 1);
                work->tex = flPS2GetSystemMemoryHandle(0xC0, 1);
                work->pal = flPS2GetSystemMemoryHandle(0x40, 1);
                cache = flPS2GetSystemBuffAdrs(work->cache);
                texh = flPS2GetSystemBuffAdrs(work->tex);
                palh = flPS2GetSystemBuffAdrs(work->pal);
                for (j = 0; j < 0x240; j++, cache++) {
                    *cache = 0;
                }
                tex.width = 0x80;
                tex.height = 0x80;
                tex.bitdepth = 0;
                tex.pitch = 0x40;
                tex.ptr = 0;
                tex.desc = 0x14;
                for (j = 0; j < 0x30; j++) {
                    *texh++ = flCreateTextureHandle(&tex, 3);
                }
            } else {
                return 0;
            }
            pal.width = 0x10;
            pal.height = 1;
            pal.bitdepth = 4;
            pal.pitch = 0x40;
            pal.ptr = 0;
            pal.desc = 0;
            pal.r.len = 8;
            pal.r.shift = 0x10;
            pal.r.mask = 0xFF;
            pal.g.len = 8;
            pal.g.shift = 8;
            pal.g.mask = 0xFF;
            pal.b.len = 8;
            pal.b.shift = 0;
            pal.b.mask = 0xFF;
            pal.a.len = 8;
            pal.a.shift = 0x18;
            pal.a.mask = 0xFF;
            data += *head;
            for (j = 0; j < 0x10; j++) {
                *palh = flCreatePaletteHandle(&pal, 3);
                flLockPalette(0, *palh, &lock, 3);
                dst = lock.ptr;
                src = (u16 *)data;
                for (k = 0; k < 0x10; k++) {
                    c = src[k];
                    c = (((c >> 15) & 1) << 31) | (((c >> 10) & 0x1F) << 3) | (((c >> 5) & 0x1F) << 11) | ((c & 0x1F) << 19);
                    dst[k] = c;
                }
                flUnlockPalette(*palh);
                data += 0x20;
                palh++;
            }
            work->data = mem;
            return i + 1;
        }
    }
    return 0;
}

extern SeqSpHandleWork SeqSpHandle[16];
s32 flPS2DmaTerminate(void);
s32 flReleasePaletteHandle(u32);
s32 flReleaseTextureHandle(u32);
void flPS2ReleaseSystemMemory(s32);
s32 flReleaseSSHandle(u32 handle);
s32 flReleaseSSHandle(u32 handle) {
    s32 i;
    SeqSpHandleWork *work;
    u32 *pal;
    u32 *tex;
    s32 j;

    if (--handle >= 0x10) {
        return 0;
    }
    work = &SeqSpHandle[handle];
    if (work->data == 0) {
        return 1;
    }
    flPS2DmaTerminate();
    pal = flPS2GetSystemBuffAdrs(work->pal);
    for (i = 0; i < 0x10; i++, pal++) {
        flReleasePaletteHandle(*pal);
    }
    flPS2ReleaseSystemMemory(work->pal);
    work->pal = 0;
    tex = flPS2GetSystemBuffAdrs(work->tex);
    for (j = 0; j < 0x30; j++, tex++) {
        flReleaseTextureHandle(*tex);
    }
    flPS2ReleaseSystemMemory(work->tex);
    work->tex = 0;
    flPS2ReleaseSystemMemory(work->cache);
    work->cache = 0;
    flPS2ReleaseSystemMemory(work->data);
    work->data = 0;
    return 1;
}

typedef struct {
    u16 key;
    s16 age;
} SSCACHE;
void flUpdateSSSystem(void);
void flUpdateSSSystem(void) {
    s32 i;
    SeqSpHandleWork *work;
    s32 j;
    SSCACHE *p;
    s32 age;

    work = SeqSpHandle;
    for (i = 0; i < 0x10; i++, work++) {
        if (work->data != 0 && work->cache != 0) {
            p = flPS2GetSystemBuffAdrs(work->cache);
            for (j = 0; j < 0x240; j++, p++) {
                age = p->age;
                if (age != 0) {
                    age--;
                    if (age == 0) {
                        *(s32 *)p = 0;
                    } else {
                        p->age = age;
                    }
                }
            }
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/fpcmp", flTransSS);

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s16 unk_10;
    s16 unk_12;
    s16 unk_14;
    s16 unk_16;
    s16 unk_18;
    s16 unk_1A;
    u32 unk_1C;
    s32 unk_20[8];
} FLTEXWORK;
extern FLTEXWORK flTexture[];
extern FLTEXWORK flPalette[];
void set_texture(u8 *packet, u32 tex, u32 pal);
void set_texture(u8 *packet, u32 tex, u32 pal) {
    FLTEXWORK *t;
    FLTEXWORK *p;

    t = &flTexture[(tex & 0xFFFF) - 1];
    p = &flPalette[(pal & 0xFFFF) - 1];
    *(unsigned long *)(packet + 0x28) = (long)t->unk_12 | ((long)(t->unk_18 / 64) << 14) | ((unsigned long)t->unk_1C << 20) | ((long)t->unk_14 << 26) | ((long)t->unk_16 << 30) | ((long)1 << 34) | ((long)p->unk_12 << 37) | ((unsigned long)p->unk_1C << 51) | ((unsigned long)2 << 61);
}

INCLUDE_ASM("asm/nonmatchings/fpcmp", apply_mat);

INCLUDE_ASM("asm/nonmatchings/fpcmp", calc_vertex);

void lz_ext3(u8 *src, u8 *dst, u8 *end);
void lz_ext3(u8 *src, u8 *dst, u8 *end) {
    s32 flag;
    s32 mask;
    s32 len;
    u8 *ref;

    mask = 0;
    do {
        if (mask == 0) {
            flag = *(s8 *)src++;
            mask = 0x80;
        }
        if (flag & mask) {
            len = *src & 0xF;
            ref = dst - (((u32)*src++ >> 4) + 1);
            *dst++ = *ref++;
            do {
                *dst++ = *ref++;
            } while (len--);
        } else {
            *dst++ = *src++;
        }
        mask >>= 1;
    } while (dst < end);
}

s32 check_cache(SSCACHE *table, s32 num, s32 key);
s32 check_cache(SSCACHE *table, s32 num, s32 key) {
    s32 i;
    s32 vacant;
    SSCACHE *p;

    vacant = -1;
    p = table + 1;
    i = num - 1;
    do {
        if (p->key == key + 1) {
            p->age = 0x18;
            return (num - i) | 0x80000000;
        }
        if (p->key == 0 && vacant < 0) {
            vacant = i;
        }
        i--;
        p++;
    } while (i != 0);
    if (vacant >= 0) {
        i = num - vacant;
        table[i].key = key + 1;
        table[i].age = 0x18;
        return i;
    }
    return 0x80000000;
}
