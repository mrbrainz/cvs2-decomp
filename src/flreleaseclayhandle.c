#include "common.h"
#include "plw.h"

typedef struct FLPS2SHADER {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ s32 (*unk_10)();
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u32 unk_20;
} FLPS2SHADER;
typedef struct FLPS2CLAY {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ FLPS2SHADER *unk_40;
    /* 0x44 */ s32 unk_44[3];
    /* 0x50 */ u8 unk_50[0x20];
    /* 0x70 */ s32 unk_70[0x20];
    /* 0xF0 */ s32 unk_F0[0x20];
} FLPS2CLAY;
extern FLPS2CLAY flPS2Clay[];
void flPS2DmaTerminate(void);
void flPS2ReleaseSystemMemory(s32);
s32 flReleaseClayHandle(u32 handle);
s32 flReleaseClayHandle(u32 handle) {
    FLPS2CLAY *clay;

    clay = &flPS2Clay[handle - 1];
    if (clay->unk_04 == 0) {
        return 0;
    }
    flPS2DmaTerminate();
    clay->unk_04 = 0;
    if (clay->unk_14 != 0) {
        flPS2ReleaseSystemMemory(clay->unk_14);
    }
    if (clay->unk_1C != 0) {
        flPS2ReleaseSystemMemory(clay->unk_1C);
    }
    if (clay->unk_20 != 0) {
        flPS2ReleaseSystemMemory(clay->unk_20);
    }
    if (clay->unk_24 != 0) {
        flPS2ReleaseSystemMemory(clay->unk_24);
    }
    plMemset(clay, 0, 0x170);
    return 1;
}

s32 flCompactClay(void);
s32 flCompactClay(void) {
    return 1;
}

extern FLPS2SHADER param_0001_0002__23;
extern FLPS2SHADER param_0001_0004__26;
extern FLPS2SHADER param_0001_0006__29;
extern FLPS2SHADER param_0002_0002__34;
extern FLPS2SHADER param_0002_0006__37;
extern FLPS2SHADER param_0007_0002__42;
extern FLPS2SHADER param_0007_0004__45;
extern FLPS2SHADER param_0008_0002__50;
extern FLPS2SHADER param_0008_0006__53;
extern FLPS2SHADER param_0009_0002__58;
extern FLPS2SHADER param_0009_0006__61;
extern FLPS2SHADER param_000f_0002__66;
extern FLPS2SHADER param_000f_0006__69;
extern FLPS2SHADER param_0010_0002__74;
extern FLPS2SHADER param_0010_0006__77;
extern FLPS2SHADER param_0011_0002__82;
extern FLPS2SHADER param_0011_0006__85;
extern FLPS2SHADER param_0012_0002__90;
extern FLPS2SHADER param_0012_0006__93;
extern FLPS2SHADER param_0015_0002__98;
extern FLPS2SHADER param_0016_0002__103;
extern FLPS2SHADER param_0017_0002__108;
extern FLPS2SHADER param_0018_0002__113;
extern FLPS2SHADER param_0019_0002__118;
extern FLPS2SHADER param_001a_0002__123;
extern FLPS2SHADER param_001b_0002__128;
extern FLPS2SHADER param_001c_0002__133;
extern FLPS2SHADER param_001d_0002__138;
extern FLPS2SHADER param_001e_0002__143;
extern FLPS2SHADER param_001f_0002__148;
extern FLPS2SHADER param_0020_0002__153;
extern FLPS2SHADER param_0021_0002__158;
extern FLPS2SHADER param_0022_0002__163;
extern FLPS2SHADER param_0023_0002__168;
extern FLPS2SHADER param_0024_0002__173;
extern FLPS2SHADER param_0025_0002__178;
extern FLPS2SHADER param_0026_0002__183;
extern FLPS2SHADER param_0027_0002__188;
extern FLPS2SHADER param_0028_0002__193;
extern FLPS2SHADER param_0029_0002__198;
extern FLPS2SHADER param_002a_0002__203;
extern FLPS2SHADER param_002b_0002__208;
extern FLPS2SHADER param_002c_0002__213;
extern FLPS2SHADER param_002f_0002__218;
extern FLPS2SHADER param_0030_0002__223;
extern FLPS2SHADER param_0031_0002__228;
extern FLPS2SHADER param_0032_0002__233;
extern FLPS2SHADER param_0100_0006__237;
extern FLPS2SHADER param_0500_0004__242;
void flPS2SetShaderParam(FLPS2CLAY *clay);
void flPS2SetShaderParam(FLPS2CLAY *clay) {
    u32 hi;
    u32 lo;
    u32 attr;

    clay->unk_3C = -1;
    clay->unk_40 = 0;
    hi = clay->unk_0C & 0xFF000000;
    lo = clay->unk_0C & 0xFFFFFF;
    attr = clay->unk_04 | clay->unk_08;
    switch (hi) {
    case 0x0:
        switch (lo) {
        case 0x102:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 0;
                clay->unk_40 = &param_0001_0002__23;
                break;
            case 0x521235:
            case 0x121235:
                clay->unk_3C = 1;
                clay->unk_40 = &param_0001_0004__26;
                break;
            case 0x21025:
            case 0x421025:
                clay->unk_3C = 2;
                clay->unk_40 = &param_0001_0006__29;
                break;
            }
            break;
        case 0x20102:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 3;
                clay->unk_40 = &param_0002_0002__34;
                break;
            case 0x21025:
            case 0x421025:
                clay->unk_3C = 4;
                clay->unk_40 = &param_0002_0006__37;
                break;
            }
            break;
        case 0x106:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 5;
                clay->unk_40 = &param_0007_0002__42;
                break;
            case 0x521235:
            case 0x121235:
                clay->unk_3C = 6;
                clay->unk_40 = &param_0007_0004__45;
                break;
            }
            break;
        case 0x100:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 7;
                clay->unk_40 = &param_0008_0002__50;
                break;
            case 0x21025:
            case 0x421025:
                clay->unk_3C = 8;
                clay->unk_40 = &param_0008_0006__53;
                break;
            }
            break;
        case 0x20100:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 9;
                clay->unk_40 = &param_0009_0002__58;
                break;
            case 0x21025:
            case 0x421025:
                clay->unk_3C = 10;
                clay->unk_40 = &param_0009_0006__61;
                break;
            }
            break;
        case 0x0:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 11;
                clay->unk_40 = &param_000f_0002__66;
                break;
            case 0x21025:
            case 0x421025:
                clay->unk_3C = 12;
                clay->unk_40 = &param_000f_0006__69;
                break;
            }
            break;
        case 0x2:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 13;
                clay->unk_40 = &param_0010_0002__74;
                break;
            case 0x21025:
            case 0x421025:
                clay->unk_3C = 14;
                clay->unk_40 = &param_0010_0006__77;
                break;
            }
            break;
        case 0x20000:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 15;
                clay->unk_40 = &param_0011_0002__82;
                break;
            case 0x21025:
            case 0x421025:
                clay->unk_3C = 16;
                clay->unk_40 = &param_0011_0006__85;
                break;
            }
            break;
        case 0x20002:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 17;
                clay->unk_40 = &param_0012_0002__90;
                break;
            case 0x21025:
            case 0x421025:
                clay->unk_3C = 18;
                clay->unk_40 = &param_0012_0006__93;
                break;
            }
            break;
        case 0x142:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 19;
                clay->unk_40 = &param_0015_0002__98;
                break;
            }
            break;
        case 0x8102:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 20;
                clay->unk_40 = &param_0016_0002__103;
                break;
            }
            break;
        case 0x28102:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 21;
                clay->unk_40 = &param_0017_0002__108;
                break;
            }
            break;
        case 0x8100:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 22;
                clay->unk_40 = &param_0018_0002__113;
                break;
            }
            break;
        case 0x8000:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 23;
                clay->unk_40 = &param_0019_0002__118;
                break;
            }
            break;
        case 0x8002:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 24;
                clay->unk_40 = &param_001a_0002__123;
                break;
            }
            break;
        case 0x28100:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 25;
                clay->unk_40 = &param_001b_0002__128;
                break;
            }
            break;
        case 0x28000:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 26;
                clay->unk_40 = &param_001c_0002__133;
                break;
            }
            break;
        case 0x28002:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 27;
                clay->unk_40 = &param_001d_0002__138;
                break;
            }
            break;
        case 0x4102:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 28;
                clay->unk_40 = &param_001e_0002__143;
                break;
            }
            break;
        case 0x24102:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 29;
                clay->unk_40 = &param_001f_0002__148;
                break;
            }
            break;
        case 0x4100:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 30;
                clay->unk_40 = &param_0020_0002__153;
                break;
            }
            break;
        case 0x24100:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 31;
                clay->unk_40 = &param_0021_0002__158;
                break;
            }
            break;
        case 0x4002:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 32;
                clay->unk_40 = &param_0022_0002__163;
                break;
            }
            break;
        case 0x24002:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 33;
                clay->unk_40 = &param_0023_0002__168;
                break;
            }
            break;
        case 0x4000:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 34;
                clay->unk_40 = &param_0024_0002__173;
                break;
            }
            break;
        case 0x24000:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 35;
                clay->unk_40 = &param_0025_0002__178;
                break;
            }
            break;
        case 0xC102:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 36;
                clay->unk_40 = &param_0026_0002__183;
                break;
            }
            break;
        case 0x2C102:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 37;
                clay->unk_40 = &param_0027_0002__188;
                break;
            }
            break;
        case 0xC100:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 38;
                clay->unk_40 = &param_0028_0002__193;
                break;
            }
            break;
        case 0x2C100:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 39;
                clay->unk_40 = &param_0029_0002__198;
                break;
            }
            break;
        case 0xC002:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 40;
                clay->unk_40 = &param_002a_0002__203;
                break;
            }
            break;
        case 0x2C002:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 41;
                clay->unk_40 = &param_002b_0002__208;
                break;
            }
            break;
        case 0xC000:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 42;
                clay->unk_40 = &param_002c_0002__213;
                break;
            }
            break;
        case 0x2C000:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 44;
                clay->unk_40 = &param_002f_0002__218;
                break;
            }
            break;
        case 0x28040:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 45;
                clay->unk_40 = &param_0030_0002__223;
                break;
            }
            break;
        case 0x2C040:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 46;
                clay->unk_40 = &param_0031_0002__228;
                break;
            }
            break;
        case 0x2C140:
            switch (attr) {
            case 0x21035:
            case 0x421035:
                clay->unk_3C = 47;
                clay->unk_40 = &param_0032_0002__233;
                break;
            }
            break;
        }
        break;
    case 0x1000000:
        switch (attr) {
        case 0x21025:
            clay->unk_3C = 48;
            clay->unk_40 = &param_0100_0006__237;
            break;
        }
        break;
    case 0x6000000:
        switch (attr) {
        case 0x521235:
        case 0x121235:
            clay->unk_3C = 49;
            clay->unk_40 = &param_0500_0004__242;
            break;
        }
        break;
    }
}
