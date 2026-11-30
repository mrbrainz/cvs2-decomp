#include "common.h"
#include "plw.h"
void vsInitVSyncProc();
void vsFinishVSyncProc();
s32 DnsDispose();
void ADNS_Finalize();

void vsInitVSyncProc(void) {

}

void vsFinishVSyncProc(void) {

}

int DnsInitialize(const char *a0, long long a1, long long a2);
int ADNS_Initialize(const char *a0, int a1, int a2);
int ADNS_Initialize(const char *a0, int a1, int a2) {
    return DnsInitialize(a0, a1, a2);
}

void ADNS_Finalize(void) {
    DnsDispose();
}

typedef struct { s32 type; s32 num; u16 *data; } CLAY_PRIM;
void __assert(const char *, s32, const char *);
extern char anon_107_003E0638[];
extern char anon_108_003E0640[];
s32 plClayGetPrimitiveSize(CLAY_PRIM *prim);
s32 plClayGetPrimitiveSize(CLAY_PRIM *prim) {
    s32 size = 0;

    switch (prim->type) {
    case 0x5000:
    {
        u16 *p = prim->data;
        s32 i;

        for (i = 0; i < prim->num; i++) {
            size += (*p & 0x3FFF) * 2 + 2;
            p += (*p & 0x3FFF) + 1;
        }
        break;
    }
    case 0x21000:
    {
        u16 *p = prim->data;
        s32 i;

        for (i = 0; i < prim->num; i++) {
            size += (*p & 0x3FFF) * 2 + 2;
            p += (*p & 0x3FFF) + 1;
        }
        break;
    }
    case 0x421000:
    {
        u16 *p = prim->data;
        s32 i;

        for (i = 0; i < prim->num; i++) {
            size += (*p & 0x3FFF) * 2 + 4;
            p += (*p & 0x3FFF) + 2;
        }
        break;
    }
    case 0x521000:
    {
        u16 *p = prim->data;
        s32 i;

        for (i = 0; i < prim->num; i++) {
            size += (*p & 0x3FFF) * 2 + 8;
            p += (*p & 0x3FFF) + 4;
        }
        break;
    }
    case 0x121000:
    {
        u16 *p = prim->data;
        s32 i;

        for (i = 0; i < prim->num; i++) {
            size += (*p & 0x3FFF) * 2 + 6;
            p += (*p & 0x3FFF) + 3;
        }
        break;
    }
    default:
        __assert(anon_107_003E0638, 0xC0, anon_108_003E0640);
        return 0;
    }
    return size;
}
