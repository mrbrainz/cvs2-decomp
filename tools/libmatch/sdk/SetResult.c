/* setresult ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct { int led; int mkey; int len; u16 code[62]; } KBDATA;
typedef struct { int sts; int cnt; int delay; int rate; u16 code; u16 buf[4]; int wp; int rp; int num; } KBREP;
typedef struct { int unk0; int code_type; int arrange; int rmode; KBREP rep; } KBDEV;
typedef struct { int max; KBDEV *dev; KBDATA old; int func; int no; void *data; } KBSYS;
typedef struct { u8 led; u8 len; u8 mkey; u8 pad3; u8 key[60]; } KBBUF;
extern KBSYS D_00552640;
extern int (*RESULT_FUNC[])(void);
int SetResult(void) {
    int ret = 0;

    if (D_00552640.func >= 1 && D_00552640.func <= 5) {
        ret = RESULT_FUNC[D_00552640.func]();
    }
    D_00552640.func = 0;
    D_00552640.data = 0;
    return ret;
}
