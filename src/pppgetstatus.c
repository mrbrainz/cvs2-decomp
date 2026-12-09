#include "common.h"
#include "plw.h"
#include "m2c.h"

typedef struct {
    u8 unk_00[4];
    u8 unk_04[4];
    s16 unk_08;
    s32 unk_0C;
    s16 unk_10;
    s16 unk_12;
    s32 unk_14[6];
} AvePppStatus;
typedef struct {
    u8 unk_00[4];
    u8 unk_04[4];
    s16 unk_08;
    s32 unk_0C;
    s16 unk_10;
    s16 unk_12;
} PppStatus;
extern s32 AveSifRPCResult;
s16 Ave_PppStatus(void *);
s16 PppGetStatus(PppStatus *arg0);
s16 PppGetStatus(PppStatus *arg0) {
    AvePppStatus st;
    s16 ret;

    ret = Ave_PppStatus(&st);
    if (AveSifRPCResult == -2) {
        return -2;
    }
    plMemcpy(arg0->unk_04, st.unk_00, 4);
    plMemcpy(arg0->unk_00, st.unk_04, 4);
    switch (st.unk_08) {
    case 0:
        arg0->unk_08 = 0;
        break;
    case 1:
        arg0->unk_08 = 1;
        break;
    case 2:
        arg0->unk_08 = 2;
        break;
    case 3:
        arg0->unk_08 = 3;
        break;
    case 4:
        arg0->unk_08 = 4;
        break;
    case 5:
        arg0->unk_08 = 5;
        break;
    case 6:
        arg0->unk_08 = 6;
        break;
    case 7:
        arg0->unk_08 = 7;
        break;
    case 8:
    default:
        arg0->unk_08 = 8;
        break;
    case 9:
        arg0->unk_08 = 9;
        break;
    }
    arg0->unk_0C = st.unk_0C;
    arg0->unk_10 = st.unk_10;
    switch (st.unk_12) {
    case 0:
        arg0->unk_12 = 0;
        break;
    case 1:
        arg0->unk_12 = 1;
        break;
    case 2:
        arg0->unk_12 = 2;
        break;
    case 3:
        arg0->unk_12 = 3;
        break;
    case 4:
        arg0->unk_12 = 4;
        break;
    case 5:
        arg0->unk_12 = 5;
        break;
    case 6:
        arg0->unk_12 = 6;
        break;
    case 7:
        arg0->unk_12 = 7;
        break;
    case 8:
        arg0->unk_12 = 8;
        break;
    case 9:
        arg0->unk_12 = 9;
        break;
    case 10:
        arg0->unk_12 = 10;
        break;
    case 11:
    default:
        arg0->unk_12 = 11;
        break;
    case 12:
        arg0->unk_12 = 12;
        break;
    case 13:
        arg0->unk_12 = 13;
        break;
    }
    return ret;
}
