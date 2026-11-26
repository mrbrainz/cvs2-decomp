#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/tmp", upd_record);

INCLUDE_ASM("asm/nonmatchings/tmp", tmp_touroku);

INCLUDE_ASM("asm/nonmatchings/tmp", tmp_snssyn);

typedef struct HashNode {
    u8 *rec;
    struct HashNode *next;
} HashNode;
typedef struct {
    s16 unk_0;
    s16 unk_2;
    s32 unk_4;
    s32 unk_8;
    u8 *rec;
} SynOut;
extern HashNode *hash_tab[];
s32 hashfunc(u8 *);
s32 ask_strncmp(u8 *, u8 *, s32);
s16 tmpoffset(u8 *);
s32 tmp_getsyn(u8 *arg0, s32 arg1, SynOut *arg2);
s32 tmp_getsyn(u8 *arg0, s32 arg1, SynOut *arg2) {
    u8 *rec;
    HashNode *node;
    s16 len;
    s32 cmp;

    for (node = hash_tab[hashfunc(arg0)]; node != 0; node = node->next) {
        rec = node->rec;
        len = rec[2];
        cmp = ask_strncmp(rec + 3, arg0, len);
        if (cmp == 0) {
            if (len == (s16)arg1) {
                break;
            }
        } else if (cmp > 0) {
            arg2->unk_2 = -1;
            return 0;
        }
    }
    if (node == 0) {
        arg2->unk_2 = -1;
        return 0;
    }
    arg2->unk_0 = 0;
    arg2->unk_2 = tmpoffset(rec);
    arg2->rec = rec;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/tmp", shift_temp);

extern u8 temp_updated;
void update_nowtmp(void);
void update_nowtmp(void) {
    temp_updated = 1;
}

INCLUDE_ASM("asm/nonmatchings/tmp", setkbuflen);

INCLUDE_ASM("asm/nonmatchings/tmp", setkbuf);

INCLUDE_ASM("asm/nonmatchings/tmp", getkbuflen);

INCLUDE_ASM("asm/nonmatchings/tmp", getkbuf);

s32 iskanji(s32 arg0);
s32 iskanji(s32 arg0);
s32 iskanji(s32 arg0) {
    s32 c = arg0 & 0xFF;
    if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC)) {
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/tmp", api_funcent);
