/* setresult ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct { int led; int mkey; int len; u16 code[62]; } KBDATA;
typedef struct { int sts; int cnt; int delay; int rate; u16 code; u16 buf[4]; int wp; int rp; int num; } KBREP;
typedef struct { int unk0; int code_type; int arrange; int rmode; KBREP rep; } KBDEV;
typedef struct { int max; KBDEV *dev; KBDATA old; int func; int no; void *data; } KBSYS;
typedef struct { u8 led; u8 len; u8 mkey; u8 pad3; u8 key[60]; } KBBUF;
extern KBSYS D_00552640;
u16 sceUsbKbCnvRawCode(int arrange, u8 mkey, u8 led, u16 code);
int cnv_keycode(int no, u8 mkey, u8 led, int len, u16 *src, u16 *dst) {
    KBDEV *dev = &D_00552640.dev[no];
    int i;
    int ret = 0;

    switch (dev->code_type) {
    case 0:
        for (i = 0; i < len && src[i] != 0; i++) {
            dst[i] = src[i];
        }
        ret = i;
        break;
    case 1:
        for (i = 0; i < len && src[i] != 0; i++) {
            dst[i] = sceUsbKbCnvRawCode(dev->arrange, mkey, led, src[i]);
        }
        ret = i;
        break;
    }
    return ret;
}
