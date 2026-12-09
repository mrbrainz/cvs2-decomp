/* setresult ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct { int led; int mkey; int len; u16 code[62]; } KBDATA;
typedef struct { int sts; int cnt; int delay; int rate; u16 code; u16 buf[4]; int wp; int rp; int num; } KBREP;
typedef struct { int unk0; int code_type; int arrange; int rmode; KBREP rep; } KBDEV;
typedef struct { int max; KBDEV *dev; KBDATA old; int func; int no; void *data; } KBSYS;
typedef struct { u8 led; u8 len; u8 mkey; u8 pad3; u8 key[60]; } KBBUF;
extern KBSYS D_00552640;
extern u16 Keycode_table_101[2][256];
extern u16 Keycode_table_106[2][256];
extern u16 Keycode_table_106_KANA[2][256];
int printf(const char *, ...);
u16 cnv_keypad(u8 led, u8 code);
u16 sceUsbKbCnvRawCode(int arrange, int mkey, int led, u16 code) {
    u16 *tbl = 0;
    int shift = (mkey & 0x22) != 0;
    u16 ret;

    switch (arrange) {
    case 0:
        tbl = Keycode_table_101[shift];
        break;
    case 1:
        tbl = Keycode_table_106[shift];
        break;
    case 2:
        tbl = Keycode_table_106_KANA[shift];
        break;
    default:
        printf("Arrangement error!\n");
        break;
    }
    if (code == 0) {
        return 0;
    }
    if (code >= 0x100) {
        return code;
    }
    ret = tbl[code];
    if (ret == 0x4000) {
        ret = cnv_keypad(led, code);
    }
    if (ret == 0x8000) {
        ret = code | 0x8000;
    }
    if (ret >= 'a' && ret <= 'z') {
        if (led & 2) {
            ret -= 0x20;
        }
    }
    return ret;
}
