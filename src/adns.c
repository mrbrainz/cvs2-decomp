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

INCLUDE_ASM("asm/nonmatchings/adns", plClayGetPrimitiveSize);
