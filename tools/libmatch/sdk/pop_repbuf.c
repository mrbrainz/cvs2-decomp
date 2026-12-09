/* setresult ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct { int led; int mkey; int len; u16 code[62]; } KBDATA;
typedef struct { int sts; int cnt; int delay; int rate; u16 code; u16 buf[4]; int wp; int rp; int num; } KBREP;
typedef struct { int unk0; int code_type; int arrange; int rmode; KBREP rep; } KBDEV;
typedef struct { int max; KBDEV *dev; KBDATA old; int func; int no; void *data; } KBSYS;
typedef struct { u8 led; u8 len; u8 mkey; u8 pad3; u8 key[60]; } KBBUF;
extern KBSYS D_00552640;
int pop_repbuf(int no, u16 *code) {
    KBREP *rep = &D_00552640.dev[no].rep;

    if (rep->num <= 0) {
        return -1;
    }
    *code = rep->buf[rep->rp++];
    if (rep->rp >= 4) {
        rep->rp = 0;
    }
    rep->num--;
    return 0;
}
