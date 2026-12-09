/* setresult ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct { int led; int mkey; int len; u16 code[62]; } KBDATA;
typedef struct { int sts; int cnt; int delay; int rate; u16 code; u16 buf[4]; int wp; int rp; int num; } KBREP;
typedef struct { int unk0; int code_type; int arrange; int rmode; KBREP rep; } KBDEV;
typedef struct { int max; KBDEV *dev; KBDATA old; int func; int no; void *data; } KBSYS;
typedef struct { u8 led; u8 len; u8 mkey; u8 pad3; u8 key[60]; } KBBUF;
extern KBSYS D_00552640;
typedef struct { int max; int now; u8 status[128]; } KBINFO;
extern u8 D_00552780[];
int SetResult_GetInfo(void) {
    KBINFO *info = D_00552640.data;
    u8 *buf = D_00552780;
    int i;

    info->max = buf[0];
    info->now = buf[1];
    for (i = 0; i < info->max; i++) {
        info->status[i] = buf[i + 2];
    }
    return 0;
}
