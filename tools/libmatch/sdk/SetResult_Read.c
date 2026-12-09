/* setresult ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct { int led; int mkey; int len; u16 code[62]; } KBDATA;
typedef struct { int sts; int cnt; int delay; int rate; u16 code; u16 buf[4]; int wp; int rp; int num; } KBREP;
typedef struct { int unk0; int code_type; int arrange; int rmode; KBREP rep; } KBDEV;
typedef struct { int max; KBDEV *dev; KBDATA old; int func; int no; void *data; } KBSYS;
typedef struct { u8 led; u8 len; u8 mkey; u8 pad3; u8 key[60]; } KBBUF;
extern KBSYS D_00552640;
extern u8 D_00552780[];
int clear_repbuf(int no);
int push_repbuf(int no, u16 code);
int pop_repbuf(int no, u16 *code);
int cnv_keycode(int no, u8 mkey, u8 led, int len, u16 *src, u16 *dst);
int SetResult_Read(void) {
    KBDATA tmp;
    u16 out[62];
    u16 code;
    KBDATA *kb = D_00552640.data;
    u8 *buf = D_00552780;
    KBDEV *dev = &D_00552640.dev[D_00552640.no];
    KBREP *rep = &dev->rep;
    u8 *src;
    u8 *dst;
    int i, j, n;

    if (buf[1] == 0xFF) {
        return -1;
    }
    if (dev->rmode == 1) {
        kb->led = buf[0];
        kb->len = buf[1];
        kb->mkey = buf[2];
        if (kb->len == 0) {
            return 0;
        }
        j = 0;
        for (i = 0; i < kb->len; i++) {
            if (buf[i + 4] != 0) {
                kb->code[j++] = buf[i + 4];
            }
        }
        kb->len = j;
        if (kb->len == 0) {
            kb->len = 1;
            kb->code[0] = 0;
        }
        cnv_keycode(D_00552640.no, kb->mkey, kb->led, kb->len, kb->code, kb->code);
        return 0;
    }
    switch (rep->sts) {
    case 0:
        break;
    case 1:
        if (rep->cnt >= rep->delay) {
            rep->cnt = 0;
            clear_repbuf(D_00552640.no);
            if (rep->delay >= 2) {
                push_repbuf(D_00552640.no, 0);
            }
            push_repbuf(D_00552640.no, rep->code);
            if (rep->rate >= 2) {
                push_repbuf(D_00552640.no, 0);
            }
            rep->sts = 2;
        }
        break;
    case 2:
        if (rep->cnt >= rep->rate) {
            rep->cnt = 0;
            push_repbuf(D_00552640.no, rep->code);
            if (rep->rate >= 2) {
                push_repbuf(D_00552640.no, 0);
            }
        }
        break;
    }
    if (buf[1] == 0) {
        if (pop_repbuf(D_00552640.no, &code) == 0) {
            kb->len = 1;
            kb->code[0] = code;
            kb->led = D_00552640.old.led;
            kb->mkey = D_00552640.old.mkey;
        } else {
            kb->len = 0;
        }
        return 0;
    }
    if (buf[4] == 1) {
        rep->sts = 0;
        kb->len = 0;
        return 0;
    }
    tmp.led = buf[0];
    tmp.len = buf[1];
    tmp.mkey = buf[2];
    j = 0;
    for (i = 0; i < tmp.len; i++) {
        if (buf[i + 4] != 0) {
            tmp.code[j++] = buf[i + 4];
        }
    }
    tmp.len = j;
    clear_repbuf(D_00552640.no);
    if (tmp.code[0] == 0 || tmp.mkey != D_00552640.old.mkey) {
        kb->len = 1;
        kb->code[0] = 0;
        kb->led = tmp.led;
        kb->mkey = tmp.mkey;
        rep->sts = 0;
        rep->code = 0;
    } else {
        if (D_00552640.old.code[0] != 0) {
            n = 0;
            for (i = 0; i < tmp.len; i++) {
                for (j = 0; j < D_00552640.old.len; j++) {
                    if (tmp.code[i] == D_00552640.old.code[j]) {
                        break;
                    }
                }
                if (j == D_00552640.old.len) {
                    kb->code[n++] = tmp.code[i];
                }
            }
            kb->len = n;
        } else {
            for (i = 0; i < tmp.len; i++) {
                kb->code[i] = tmp.code[i];
            }
            kb->len = i;
        }
        kb->led = tmp.led;
        kb->mkey = tmp.mkey;
        cnv_keycode(D_00552640.no, kb->mkey, kb->led, kb->len, kb->code, kb->code);
        if (kb->len > 0) {
            rep->code = kb->code[kb->len - 1];
            if (rep->delay > 0 && rep->rate > 0) {
                rep->sts = 1;
            }
        } else {
            cnv_keycode(D_00552640.no, tmp.mkey, tmp.led, tmp.len, tmp.code, out);
            for (i = 0; i < tmp.len; i++) {
                if (out[i] == rep->code) {
                    break;
                }
            }
            if (i == tmp.len) {
                rep->sts = 0;
                kb->len = 1;
                kb->code[0] = 0;
                kb->led = tmp.led;
                kb->mkey = tmp.mkey;
            }
        }
    }
    src = (u8 *)&tmp;
    dst = (u8 *)&D_00552640.old;
    for (i = 0; i < sizeof(KBDATA); i++) {
        *dst++ = *src++;
    }
    return 0;
}
