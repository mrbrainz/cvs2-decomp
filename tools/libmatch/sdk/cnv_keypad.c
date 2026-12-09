/* setresult ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct { int led; int mkey; int len; u16 code[62]; } KBDATA;
typedef struct { int sts; int cnt; int delay; int rate; u16 code; u16 buf[4]; int wp; int rp; int num; } KBREP;
typedef struct { int unk0; int code_type; int arrange; int rmode; KBREP rep; } KBDEV;
typedef struct { int max; KBDEV *dev; KBDATA old; int func; int no; void *data; } KBSYS;
typedef struct { u8 led; u8 len; u8 mkey; u8 pad3; u8 key[60]; } KBBUF;
extern KBSYS D_00552640;
typedef struct { u8 key; u16 code; } KEYPAD;
extern KEYPAD Keypad_table[2][21];
u16 cnv_keypad(int led, u8 code) {
    unsigned int i;
    u16 ret = code;

    i = 0;
    while (1) {
        if (code == Keypad_table[led & 1][i].key) {
            ret = Keypad_table[led & 1][i].code | 0x4000;
            break;
        }
        i++;
        if (i >= 21) {
            break;
        }
    }
    return ret;
}
