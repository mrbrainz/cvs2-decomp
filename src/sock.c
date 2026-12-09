#include "common.h"
#include "plw.h"
#include "m2c.h"

s64 DnsGetTicket();
s32 gethostbyname_ps2_0(char *arg0);
s32 gethostbyname_ps2_0(char *arg0) {
    s16 temp_v0;

    temp_v0 = DnsGetTicket(arg0);
    switch (temp_v0) {
    case 0xFFFC:
        return -1;
    default:
        return temp_v0;
    }
}

s32 DnsLookUp(s32, s32 *);
s32 gethostbyname_ps2_1(s32 arg0);
s32 gethostbyname_ps2_1(s32 arg0) {
    s32 addr;

    switch (DnsLookUp(arg0, &addr)) {
    case 1:
        break;
    case 0xFFFE:
        return 0;
    case 0xFFFD:
    case 0xFFFC:
    default:
        return -1;
    }
    return addr;
}

typedef struct {
    s32 addr;
    s16 port1;
    s16 port2;
} TcpOpenParam;
s32 TcpOpen(TcpOpenParam *);
extern u8 HeaderReadedFlag;
extern s32 LobbyDataLength;
extern s32 ReadedDataLength;
s32 connect_ps2(s32 arg0, s32 arg1, s32 arg2);
s32 connect_ps2(s32 arg0, s32 arg1, s32 arg2) {
    TcpOpenParam param;
    s32 ret;

    param.addr = arg0;
    param.port1 = arg1;
    param.port2 = arg2;
    ret = TcpOpen(&param);
    ReadedDataLength = 0;
    LobbyDataLength = 0;
    HeaderReadedFlag = 0;
    return ret;
}

s32 sock_read(s32 arg0, void *arg1, s32 arg2);
typedef struct {
    s16 status;
    s16 unk_2;
    u16 readable;
} TcpStatusInfo;
s32 TcpStatus(s32, TcpStatusInfo *);
s32 select_ps2(s32 arg0, u8 *arg1, u8 *arg2);
s32 select_ps2(s32 arg0, u8 *arg1, u8 *arg2) {
    TcpStatusInfo info;
    s32 len;
    s32 rest;

    if (TcpStatus(arg0, &info) == -1) {
        return 0;
    }
    if (HeaderReadedFlag == 0 && info.readable >= 0xC) {
        sock_read(arg0, arg1, 0xC);
        HeaderReadedFlag = 1;
        LobbyDataLength = (u16)(arg1[4] << 8);
        LobbyDataLength += arg1[5];
        ReadedDataLength = 0;
        LobbyDataLength = (u16)LobbyDataLength;
        info.readable -= 0xC;
    }
    if (HeaderReadedFlag != 0) {
        rest = LobbyDataLength - ReadedDataLength;
        if (rest == 0) {
            ReadedDataLength = 0;
            LobbyDataLength = 0;
            HeaderReadedFlag = 0;
            return 1;
        }
        len = (info.readable < rest) ? info.readable : rest;
        if (0 < len) {
            sock_read(arg0, arg2 + ReadedDataLength, len);
            ReadedDataLength += len;
            if (LobbyDataLength == ReadedDataLength) {
                ReadedDataLength = 0;
                LobbyDataLength = 0;
                HeaderReadedFlag = 0;
                return 1;
            }
        }
    }
    return 0;
}

s32 TcpClose();
s32 sock_close(s32 arg0);
s32 sock_close(s32 arg0) {
    return TcpClose();
}

s32 TcpRead(s32, void *, s16);
s32 sock_read(s32 arg0, void *arg1, s32 arg2) {
    return TcpRead(arg0, arg1, arg2);
}

s32 TcpWrite(s32, void *, s16);
s32 sock_write(s32 arg0, void *arg1, s32 arg2);
s32 sock_write(s32 arg0, void *arg1, s32 arg2) {
    return TcpWrite(arg0, arg1, arg2);
}

s64 TcpInitialize();
s32 AT_init(s32 arg0);
s32 AT_init(s32 arg0) {
    return (s32) ((s16) (TcpInitialize()));
}

s64 TcpTerminate();
s32 AT_disp(s32 arg0);
s32 AT_disp(s32 arg0) {
    return (s32) ((s16) (TcpTerminate()));
}

s32 PppInitialize();
s32 AvepppInitialize(void);
s32 AvepppInitialize(void) {
    s32 var_v0;

    if (PppInitialize() == -1) {
        var_v0 = -1;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}

s32 AvepppTerminate(void);
s32 AvepppTerminate(void) {
    return PppCleanup();
}

void AvepppSetDns(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void AvepppSetDns(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {

}

s32 PppGetDns();
void AvepppGetDns(u64 *arg0, u64 *arg1, u64 *arg2, u64 *arg3, u64 *arg4, u64 *arg5);
void AvepppGetDns(u64 *arg0, u64 *arg1, u64 *arg2, u64 *arg3, u64 *arg4, u64 *arg5) {
    s32 dns[6];

    PppGetDns(dns);
    *arg0 = (((*(u32 *)&dns[0]) >> 24) & 0xFF) | (((*(u32 *)&dns[0]) >> 8) & 0xFF00) | (((*(u32 *)&dns[0]) << 8) & 0xFF0000) | (((*(u32 *)&dns[0]) << 24) & 0xFF000000);
    *arg1 = (((*(u32 *)&dns[1]) >> 24) & 0xFF) | (((*(u32 *)&dns[1]) >> 8) & 0xFF00) | (((*(u32 *)&dns[1]) << 8) & 0xFF0000) | (((*(u32 *)&dns[1]) << 24) & 0xFF000000);
    *arg2 = (((*(u32 *)&dns[2]) >> 24) & 0xFF) | (((*(u32 *)&dns[2]) >> 8) & 0xFF00) | (((*(u32 *)&dns[2]) << 8) & 0xFF0000) | (((*(u32 *)&dns[2]) << 24) & 0xFF000000);
    *arg3 = (((*(u32 *)&dns[3]) >> 24) & 0xFF) | (((*(u32 *)&dns[3]) >> 8) & 0xFF00) | (((*(u32 *)&dns[3]) << 8) & 0xFF0000) | (((*(u32 *)&dns[3]) << 24) & 0xFF000000);
    *arg4 = (((*(u32 *)&dns[4]) >> 24) & 0xFF) | (((*(u32 *)&dns[4]) >> 8) & 0xFF00) | (((*(u32 *)&dns[4]) << 8) & 0xFF0000) | (((*(u32 *)&dns[4]) << 24) & 0xFF000000);
    *arg5 = (((*(u32 *)&dns[5]) >> 24) & 0xFF) | (((*(u32 *)&dns[5]) >> 8) & 0xFF00) | (((*(u32 *)&dns[5]) << 8) & 0xFF0000) | (((*(u32 *)&dns[5]) << 24) & 0xFF000000);
}

typedef struct {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
} AvepppModem;
typedef struct {
    s16 unk_0;
    s16 unk_2;
    s32 unk_4;
    s32 unk_8;
    s32 unk_C;
} AvepppLine;
typedef struct {
    AvepppModem *modem;
    AvepppLine *line;
    s32 unk_8;
    s32 unk_C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
} AvepppParam;
typedef struct {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
} PppModem;
typedef struct {
    s16 unk_0;
    s16 unk_2;
    s32 unk_4;
} PppLine;
typedef struct {
    PppModem *modem;
    PppLine *line;
    s32 unk_8;
    s32 unk_C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
} PppConfig;
typedef struct {
    PppConfig *config;
    s16 unk_4;
} PppStartParam;
s64 PppStart();
s32 AvepppOpen(AvepppParam *arg0);
s32 AvepppOpen(AvepppParam *arg0) {
    PppConfig config;
    PppStartParam start;
    PppModem modem;
    PppLine line;

    start.unk_4 = 0;
    start.config = &config;
    config.unk_8 = arg0->unk_C;
    config.unk_C = arg0->unk_10;
    config.unk_10 = arg0->unk_14;
    config.unk_14 = arg0->unk_18;
    config.unk_18 = arg0->unk_1C;
    config.modem = &modem;
    config.line = &line;
    modem.unk_0 = 6;
    switch (arg0->modem->unk_2) {
    case 0:
        modem.unk_2 = 0;
        break;
    case 1:
        modem.unk_2 = 1;
        break;
    }
    switch (arg0->modem->unk_4) {
    case 0:
        modem.unk_4 = 2;
        break;
    case 1:
        modem.unk_4 = 1;
        break;
    case 2:
        modem.unk_4 = 0;
        break;
    }
    switch (arg0->modem->unk_6) {
    case 0:
        modem.unk_6 = 1;
        break;
    case 1:
        modem.unk_6 = 0;
        break;
    }
    switch (arg0->modem->unk_8) {
    case 0:
        modem.unk_8 = 0;
        break;
    case 1:
        modem.unk_8 = 1;
        break;
    case 2:
        modem.unk_8 = 2;
        break;
    }
    switch (arg0->line->unk_0) {
    case 0:
        line.unk_0 = 0;
        break;
    case 1:
        line.unk_0 = 1;
        break;
    }
    switch (arg0->line->unk_2) {
    case 0:
        line.unk_2 = 0;
        break;
    case 1:
        line.unk_2 = 1;
        break;
    }
    line.unk_4 = arg0->line->unk_C;
    return (s16)PppStart(&start);
}

s64 PppFinish();
s32 AvepppClose(s16 arg0);
s32 AvepppClose(s16 arg0) {
    return (s16)PppFinish(arg0);
}

typedef struct {
    s32 unk_0;
    s32 unk_4;
    s16 unk_8;
    s32 unk_C;
    s16 unk_10;
    s16 unk_12;
} PppStatus;
typedef struct {
    u8 unk_0[8];
    u8 unk_8[8];
    s16 unk_10;
    s64 unk_18;
    s16 unk_20;
    s16 unk_22;
} AvepppStatus;
s32 PppGetStatus();
s32 AvepppGetStatus(AvepppStatus *arg0);
s32 AvepppGetStatus(AvepppStatus *arg0) {
    PppStatus status;
    s32 ret;

    ret = PppGetStatus(&status);
    memcpy(arg0->unk_0, &status.unk_4, 8);
    memcpy(arg0->unk_8, &status.unk_0, 8);
    switch (status.unk_8) {
    case 0:
        arg0->unk_10 = 0;
        break;
    case 1:
        arg0->unk_10 = 1;
        break;
    case 2:
        arg0->unk_10 = 2;
        break;
    case 3:
        arg0->unk_10 = 3;
        break;
    case 4:
        arg0->unk_10 = 4;
        break;
    case 5:
        arg0->unk_10 = 5;
        break;
    case 6:
        arg0->unk_10 = 6;
        break;
    case 7:
        arg0->unk_10 = 7;
        break;
    case 8:
    case 9:
    default:
        arg0->unk_10 = 8;
        break;
    }
    arg0->unk_18 = status.unk_C;
    arg0->unk_20 = status.unk_10;
    switch (status.unk_12) {
    case 0:
        arg0->unk_22 = 0;
        break;
    case 1:
        arg0->unk_22 = 1;
        break;
    case 2:
        arg0->unk_22 = 2;
        break;
    case 4:
        arg0->unk_22 = 4;
        break;
    case 5:
        arg0->unk_22 = 5;
        break;
    case 6:
        arg0->unk_22 = 6;
        break;
    case 7:
        arg0->unk_22 = 7;
        break;
    case 8:
        arg0->unk_22 = 8;
        break;
    case 3:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    default:
        arg0->unk_22 = 3;
        break;
    }
    return ret;
}
