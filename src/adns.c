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

INCLUDE_ASM("asm/nonmatchings/adns", ADNS_Initialize);

void ADNS_Finalize(void) {
    DnsDispose();
}

INCLUDE_ASM("asm/nonmatchings/adns", plClayGetPrimitiveSize);
