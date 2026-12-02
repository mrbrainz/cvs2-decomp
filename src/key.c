#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 apiask_28_OpenDic();
static void comkan_init();

extern s32 kb_work[];
extern s8 kbd_act_flag;
void kbd_exit();
void kbd_exit(void) {
    if (kbd_act_flag != 0) {
        kbd_act_flag = 0;
        kb_work[1] = -1;
    }
}

s32 alt_key_ck();
s32 ctrl_key_ck();
extern s8 dcon_tk_w[];
extern u8 kbd[8];
s32 kbd_reset_ck(void);
s32 kbd_reset_ck(void) {
    if (Sys->unk_03B[0xB] != 5 || (u8)*dcon_tk_w != 1) {
        return 0;
    }
    if (alt_key_ck() == 0) {
        return 0;
    }
    if (ctrl_key_ck() == 0) {
        return 0;
    }
    return (kbd[2] != 0x4C) ^ 1;
}

s32 kb_input_ck(void);
s32 kb_input_ck(void) {
    u8 k;

    if ((s16)tk_sw_on_ck(0x200) != 0) {
        return 1;
    }
    k = kbd[2];
    if (k < 4 || !(k < 0x3A || k > 0x48) || !(k < 0x53 || k > 0x86) || !(k < 0x8C)) {
        return 0;
    }
    switch (k) {
    case 0x29:
    case 0x2A:
    case 0x2B:
    case 0x31:
    case 0x35:
    case 0x39:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x88:
    case 0x8A:
    case 0x8B:
        return 0;
    }
    return 1;
}

static M2C_UNK skb_exec(void);
static M2C_UNK skb_exec(void);
extern void *tk_eff_set(s32, s16, void *);
static void tk_eff_mv_window();
extern void *kb;
extern u16 tk_dc_sw[];
extern u8 kouho[];
extern u8 kouzoku[];
extern u8 basebuf[];
extern u8 inbuf[];
void kb_input_init(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void kb_input_init(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    M2C_UNK var_a1;
    s32 var_s1;
    u32 temp_v0_2;
    void *temp_v0;

    kb = kb_work;
    var_s1 = arg3;
    memset((s32) kb, 0, 0x60);
    M2C_FIELD(kb, s32 *, 0x3C) = (s32) *tk_dc_sw;
    M2C_FIELD(kb, u8 *, 0x53) = (u8) *kbd;
    M2C_FIELD(kb, s32 *, 8) = arg4;
    if (var_s1 > 0x7F) {
        var_s1 = 0x7F;
    }
    M2C_FIELD(kb, s32 *, 0xC) = arg0;
    M2C_FIELD(kb, s32 *, 0x10) = arg1;
    M2C_FIELD(kb, s32 *, 0x14) = arg2;
    M2C_FIELD(kb, s32 *, 0x18) = var_s1;
    memset((s32) kouho, 0, 0x80);
    var_a1 = 0;
    memset((s32) kouzoku, 0, 0x80);
    if (!(arg4 & 0x80)) {
        temp_v0 = (void *) (tk_eff_set(1, 7, (s32 *) tk_eff_mv_window));
        var_a1 = 0x4099999A;
        M2C_FIELD(temp_v0, void **, 0x14) = (void *) kb;
        M2C_FIELD(temp_v0, f32 *, 0x30) = (f32) arg0;
        M2C_FIELD(temp_v0, f32 *, 0x34) = (f32) arg1;
        M2C_FIELD(temp_v0, s32 *, 0x38) = 0x4099999A;
        M2C_FIELD(kb, s32 *, 0xC) = (s32) (arg0 + 0x8C);
        M2C_FIELD(kb, s32 *, 0x10) = (s32) (arg1 + 0xE4);
    }
    M2C_FIELD(kb, s8 *, 0x4F) = 4;
    temp_v0_2 = M2C_FIELD(kb, s32 *, 8) & ~0x80;
    switch (temp_v0_2) {
    default:
        M2C_FIELD(kb, s8 *, 0x4A) = 1;
        /* fallthrough */
    case 0:
        M2C_FIELD(kb, s8 *, 0x4B) = 4;
        break;
    case 5:
        M2C_FIELD(kb, s8 *, 0x4A) = 0xA;
        M2C_FIELD(kb, s8 *, 0x4B) = 2;
        break;
    case 6:
        M2C_FIELD(kb, s8 *, 0x4A) = 0x32;
        M2C_FIELD(kb, s8 *, 0x4B) = 2;
        break;
    case 4:
        M2C_FIELD(kb, s8 *, 0x4A) = 6;
        M2C_FIELD(kb, s8 *, 0x4B) = 2;
        break;
    case 1:
    case 2:
        M2C_FIELD(kb, s8 *, 0x4A) = 2;
        M2C_FIELD(kb, s8 *, 0x4B) = 3;
        break;
    case 7:
        M2C_FIELD(kb, s8 *, 0x4A) = 0x62;
        M2C_FIELD(kb, s8 *, 0x4B) = 3;
        break;
    }
    skb_exec();
    memset((s32) basebuf, 0, 0x80);
    memset((s32) inbuf, 0, 0x80);
    strcpy((s32 *) basebuf, M2C_FIELD(kb, s32 *, 0x14));
    M2C_FIELD(kb, s8 *, 0x50) = strlen((s32 *) basebuf);
    comkan_init();
    kbd_act_flag = 1;
}

extern void *kb;
static void disp_input(void);
static void kbd_main(void);
static void skb_main(void);
extern u8 basebuf[];
s32 kb_input_sub();
s32 kb_input_sub(void) {
    kbd_main();
    skb_main();
    if (M2C_FIELD(kb, s32 *, 4) == 0) {
        disp_input();
    }
    if (M2C_FIELD(kb, s32 *, 4) == 1) {
        strcpy(M2C_FIELD(kb, s32 **, 0x14), (s32) (void *)basebuf);
    }
    if (M2C_FIELD(kb, s32 *, 4) != 0) {
        kbd_act_flag = 0;
    }
    return M2C_FIELD(kb, s32 *, 4);
}

static s32 skb_on_ck(s32 arg0);
static s32 skb_on_ck(s32 arg0)
{
  s32 cur;
  s32 edge;
  cur = *((s32 *) (((s8 *) kb) + 0x3C));
  edge = (~(*((s32 *) (((s8 *) kb) + 0x40)))) & cur;
  if (edge != 0)
  {
    *((u8 *) (((s8 *) kb) + 0x48)) = 0;
  }
  if ((cur & arg0) != 0)
  {
    u8 *p = (u8 *) kb + 0x48;
    if (!((*((u8 *) (((s8 *) kb) + 0x48))) & 0x80))
    {
      if ((edge & arg0) != 0)
      {
        *p = 0x9E;
        *((s32 *) (((s8 *) kb) + 0x44)) = arg0;
        return 1;
      }
    }
    else
      if (arg0 == (*((s32 *) (((s8 *) kb) + 0x44))))
    {
      s32 t = *p - 1;
      *p = t;
      if ((t & 0xFF) == 0x80)
      {
        *((u8 *) (((s8 *) kb) + 0x48)) = 0x84;
        return 1;
      }
    }
  }
  else
    if (arg0 == (*((s32 *) (((s8 *) kb) + 0x44))))
  {
    *((s32 *) (((s8 *) kb) + 0x44)) = 0;
    *((u8 *) (((s8 *) kb) + 0x48)) = 0;
  }
  return 0;
}

static void key_space();
static void cmd_backspace(s32 arg0);
static void skb_shot_ck(void);
static void skb_kill();
static void skb_kill();
static void skb_kill();
static void cmd_mode_chg2(void);
static void cmd_kakutei_all(void);
static void cmd_han_zen();
static void cmd_kakutei_all(void);
static void kbd_kill();
static void kbd_kill();
extern u16 tk_dc_sw[];
extern u8 inbuf[];
static s32 skb_on_ck(s32 arg0);
extern u8 csr_next[];
static void skb_main(void) {
    s32 var_a1;

    M2C_FIELD(kb, s32 *, 0x40) = (s32) M2C_FIELD(kb, s32 *, 0x3C);
    M2C_FIELD(kb, s32 *, 0x3C) = (s32) *tk_dc_sw;
    if (M2C_FIELD(kb, u8 *, 0x49) == 0) {
        if (skb_on_ck(0x8F3F) != 0) {
            kbd_kill();
            skb_exec();
            return;
        }
    }
    if (skb_on_ck(0x20) != 0) {
        skb_shot_ck();
    } else if (skb_on_ck(0x10) != 0) {
        cmd_backspace(0);
        Sound_Heart_SYSTEM(0, 0x9C);
    } else if (skb_on_ck(0x100) != 0) {
        key_space(1);
        Sound_Heart_SYSTEM(0, 0x9B);
    } else if (skb_on_ck(0x200) != 0) {
        if (*inbuf != 0) {
            cmd_kakutei_all();
            Sound_Heart_SYSTEM(0, 0x9B);
        } else {
            M2C_FIELD(kb, s32 *, 4) = 1;
            Sound_Heart_SYSTEM(0, 0x92);
        }
    } else if (skb_on_ck(0x800) != 0) {
        cmd_han_zen();
        Sound_Heart_SYSTEM(0, 0x9B);
    } else if (skb_on_ck(0x400) != 0) {
        cmd_mode_chg2();
        Sound_Heart_SYSTEM(0, 0x9B);
    } else {
        if (skb_on_ck(4) != 0) {
            var_a1 = 0;
        } else if (skb_on_ck(8) != 0) {
            var_a1 = 1;
        } else if (skb_on_ck(1) != 0) {
            var_a1 = 2;
        } else if (skb_on_ck(2) != 0) {
            var_a1 = 3;
        } else {
            return;
        }
        M2C_FIELD(kb, u8 *, 0x4F) = (u8) *(var_a1 + (csr_next + (M2C_FIELD(kb, u8 *, 0x4F) * 4)));
        skb_kill();
        skb_exec();
        Sound_Heart_SYSTEM(0, 0x9A);
    }
}

static void cmd_hankaku();
static void cmd_exit();
static void cmd_prev_bun(void);
static void cmd_input();
static void cmd_input();
static void cmd_dakuten();
static void cmd_handakuten();
static void cmd_input();
static void key_enter();
static void cmd_dakuten();
static void cmd_handakuten();
static void cmd_delete(void);
static void key_r_cursor(void);
static void key_l_cursor();
static void cmd_mode_chg(void);
static void cmd_next_bun(void);
static void cmd_komoji(void);
static void cmd_zenkaku(void);
static void skb_shot_ck(void) {
    u8 temp_v1;
    u8 temp_v1_2;

    temp_v1 = M2C_FIELD(kb, u8 *, 0x4F);
    switch (temp_v1) {                              /* irregular */
    case 0x0:
    case 0x1:
    case 0x2:
    case 0x3:
        cmd_mode_chg();
        break;
    case 0x4:
        cmd_zenkaku();
        break;
    case 0x47:
        cmd_hankaku();
        break;
    case 0x5:
        key_l_cursor();
        break;
    case 0x6:
        key_r_cursor();
        break;
    case 0x7:
        cmd_prev_bun();
        break;
    case 0x8:
        cmd_next_bun();
        break;
    case 0x9:
        cmd_exit();
        break;
    case 0x26:
        cmd_komoji();
        break;
    case 0x3E:
        cmd_dakuten();
        break;
    case 0x3F:
        cmd_handakuten();
        break;
    case 0x45:
        key_space(0);
        break;
    case 0x46:
        key_enter();
        break;
    case 0x48:
        cmd_delete();
        break;
    case 0x49:
        cmd_backspace(1);
        break;
    default:
        cmd_input();
        break;
    }
    temp_v1_2 = M2C_FIELD(kb, u8 *, 0x4F);
    if (temp_v1_2 == 9 || (temp_v1_2 == 0x46 && M2C_FIELD(kb, s32 *, 4) != 0)) {
        Sound_Heart_SYSTEM(0, 0x92);
    } else {
        Sound_Heart_SYSTEM(0, 0x9B);
    }
}

static void kbd_input(void);
static void kbd_main(void) {
    u8 *k;
    u8 *p;

    M2C_FIELD(kb, u8 *, 0x54) = M2C_FIELD(kb, u8 *, 0x53);
    M2C_FIELD(kb, u8 *, 0x53) = kbd[0];
    k = kb;
    p = k + 0x52;
    if (!(*p & 0x80)) {
block_1:
        if (M2C_FIELD(kb, u8 *, 0x53) != 0 && M2C_FIELD(kb, u8 *, 0x53) != M2C_FIELD(kb, u8 *, 0x54)) {
            M2C_FIELD(kb, u8 *, 0x52) = 0x9E;
            kbd_input();
        }
    } else if (k[0x53] == k[0x54]) {
        if (--*p == 0x80) {
            M2C_FIELD(kb, u8 *, 0x52) = 0x84;
            kbd_input();
        }
    } else {
        *p = 0;
        goto block_1;
    }
}

static void kmj_kill();
static void kmj_kill();
static void kmj_kill();
static void key_esc();
static void key_backspace(void);
static void key_dakuten();
static void key_handakuten();
static void kbd_exec(void);
static void key_han_zen();
static void key_eisuu();
static void key_f1(void);
static void key_f2(void);
static void key_f6();
static void key_f7();
static void key_home();
static void key_delete();
static void key_end();
static void key_kata_hira();
static void key_henkan();
static void key_muhenkan();
static void kbd_input(void) {
    u8 c;

    if (M2C_FIELD(kb, u8 *, 0x49) != 0) {
        kmj_kill();
        skb_kill();
        kbd_exec();
    }
    c = M2C_FIELD(kb, u8 *, 0x53);
    if (c < 4 || (c >= 0x41 && c <= 0x48) || (c >= 0x53 && c <= 0x86) || c >= 0x8C) {
        return;
    }
    switch (c) {
    case 0x31:
    case 0x3C:
    case 0x3D:
    case 0x3E:
    case 0x49:
    case 0x4B:
    case 0x4E:
        return;
    case 0x28:
        key_enter();
        break;
    case 0x29:
        key_esc();
        break;
    case 0x2A:
        key_backspace();
        break;
    case 0x2C:
        key_space(0);
        break;
    case 0x2F:
        key_dakuten();
        break;
    case 0x30:
        key_handakuten();
        break;
    case 0x35:
        key_han_zen();
        break;
    case 0x39:
        key_eisuu();
        break;
    case 0x3A:
        key_f1();
        break;
    case 0x3B:
        key_f2();
        break;
    case 0x3F:
        key_f6();
        break;
    case 0x40:
        key_f7();
        break;
    case 0x4A:
        key_home();
        break;
    case 0x4C:
        key_delete();
        break;
    case 0x4D:
        key_end();
        break;
    case 0x4F:
        key_r_cursor();
        break;
    case 0x50:
        key_l_cursor();
        break;
    case 0x51:
        cmd_next_bun();
        break;
    case 0x52:
        cmd_prev_bun();
        break;
    case 0x88:
        key_kata_hira();
        break;
    case 0x8A:
        key_henkan();
        break;
    case 0x8B:
        key_muhenkan();
        break;
    default:
        cmd_input();
        break;
    }
    if (c == 0x29 || (c == 0x28 && M2C_FIELD(kb, s32 *, 4) != 0)) {
        Sound_Heart_SYSTEM(0, 0x92);
    } else {
        Sound_Heart_SYSTEM(0, 0x9B);
    }
}

extern u8 kbd[8];
s32 alt_key_ck(void) {
    return kbd[3] & 0x44;
}

s32 shift_key_ck();
s32 shift_key_ck(void) {
    return kbd[3] & 0x22;
}

s32 ctrl_key_ck(void) {
    return kbd[3] & 0x11;
}

typedef long long s64;
typedef unsigned long long u64;
#define M2C_MACROS_H
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_LWL(expr) (expr)
#define M2C_FIRST3BYTES(expr) (expr)
#define M2C_UNALIGNED32(expr) (expr)
#define M2C_ERROR(desc) (0)
#define M2C_TRAP_IF(cond) (0)
#define M2C_BREAK() (0)
#define M2C_SYNC() (0)
#define M2C_DCACHE_CLEAN(addr) (0)
#define M2C_DCACHE_INVALIDATE(addr) (0)
#define M2C_DCACHE_CLEAN_INVALIDATE(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO_LOCKED(addr) (0)
#define M2C_ICACHE_INVALIDATE(addr) (0)
#define M2C_PREFETCH(addr) (0)
#define M2C_PREFETCH_STORE(addr) (0)
#define GLUE_F64(a, b) (0.0)
#define MULT_HI(a, b) (0)
#define MULTU_HI(a, b) (0)
#define DMULT_HI(a, b) (0)
#define DMULTU_HI(a, b) (0)
#define CLZ(x) (0)
#define REVERSE_BITS(x) (0)
#define ROTATE_RIGHT(x, shift) (0)
#define ARM_RRX(x, carry) (0)
#define BSWAP32(x) (0)
#define BSWAP16(x) (0)
#define BSWAP16X2(x) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#define M2C_MEMCPY_ALIGNED memcpy
#define M2C_MEMCPY_UNALIGNED memcpy
#define M2C_STRUCT_COPY memcpy
#define M2C_LOAD_SR() (0)
#define M2C_LOAD_GBR() (0)
#define M2C_LOAD_VBR() (0)
#define M2C_STORE_SR(a)
#define M2C_STORE_GBR(a)
#define M2C_STORE_VBR(a)
#define M2C_CMP_STR(a, b) (0)
#define M2C_TAS_B(a) (0)
extern void *kb;
static s32 inp_mode_get();
static s32 inp_mode_get(void) {
    return M2C_FIELD(kb, u8 *, 0x4B) & 3;
}

static M2C_UNK inp_mode_set(M2C_UNK arg0);
static M2C_UNK inp_mode_set(M2C_UNK arg0) {
    *(u8 *)((u8 *)kb + 0x4B) &= 0xC;
    *(u8 *)((u8 *)kb + 0x4B) |= (u8)arg0;
}

static s32 zenkaku_ck();
static s32 zenkaku_ck(void) {
    return M2C_FIELD(kb, u8 *, 0x4B) & 4;
}

static void zenkaku_chg();
static void zenkaku_chg(void) {
    M2C_FIELD(kb, u8 *, 0x4B) ^= 4;
}

static s32 kanainp_ck();
static s32 kanainp_ck(void) {
    return M2C_FIELD(kb, u8 *, 0x4B) & 8;
}

static void kanainp_chg();
static void kanainp_chg(void) {
    M2C_FIELD(kb, u8 *, 0x4B) ^= 8;
}

static void kanainp_set();
static void kanainp_set(void) {
    M2C_FIELD(kb, u8 *, 0x4B) |= 8;
}

static void kanainp_clr();
static void kanainp_clr(void) {
    M2C_FIELD(kb, u8 *, 0x4B) &= 0xF7;
}

static s32 letlenB(u8 *arg0, s32 arg1);
static s32 letlenB(u8 *arg0, s32 arg1) {
    s32 k;
    s32 c;
    s32 i;
    s32 len;
    s32 f;

    k = 0;
    len = 0;
    while ((c = *arg0) != 0 && len < arg1) {
        f = (c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0x100);
        if (f) {
            k = 2;
        } else {
            k = 1;
        }
        len += k;
        for (i = 0; i < k; i++) {
            arg0++;
        }
    }
    return k;
}

s32 letlenU(u8 *arg0, s32 arg1);
s32 letlenU(u8 *arg0, s32 arg1) {
    u8 *p;
    s32 i;
    s32 c;
    s32 k;
    s32 step;

    p = arg0;
    if (strlen(arg0) == 0) {
        return 0;
    }
    i = 0;
    while (*p != 0 && i < arg1) {
        c = *p;
        k = (c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0x100);
        step = k ? 2 : 1;
        i += step;
        p += step;
    }
    if (i > arg1) {
        return -1;
    }
    c = arg0[arg1];
    k = (c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0x100);
    return k ? 2 : 1;
}

M2C_UNK strcat(char *, char *);
static s32 insert(char *arg0, char *arg1, s32 arg2, s32 arg3);
static s32 insert(char *arg0, char *arg1, s32 arg2, s32 arg3) {
    char sp60[128];
    s32 temp_s3;
    char *temp_s0;

    temp_s3 = strlen(arg0);
    if (arg3 < (temp_s3 + strlen(arg1))) {
        arg1[((arg3 - temp_s3) / 2) * 2] = 0;
    }
    temp_s0 = arg0 + arg2;
    strcpy(sp60, temp_s0);
    *temp_s0 = 0;
    strcat(arg0, arg1);
    strcat(arg0, sp60);
    return strlen(arg1);
}

static s32 dakuten_ck(u8 *arg0);
static s32 dakuten_ck(u8 *arg0) {
    s32 i;
    u16 key;
    u8 n;
    u8 *p;
    u8 pos;

    pos = M2C_FIELD(kb, u8 *, 0x4D);
    if (pos < 2) {
        return 0;
    }
    p = &inbuf[pos - 2];
    key = (p[0] << 8) | p[1];
    n = (u32)strlen(arg0) >> 2;
    i = 0;
    for (; (i & 0xFF) < n; arg0 += 4) {
        u16 c = ((u16)(arg0[0] << 8)) | arg0[1];
        if (c == key) {
            p[0] = arg0[2];
            p[1] = arg0[3];
            M2C_FIELD(kb, u8 *, 0x4E) = 0;
            return 1;
        }
        i = (i + 1) & 0xFF;
    }
    return 0;
}

static s32 delete_all(u8 *arg0, u32 arg1);
static s32 delete_all(u8 *arg0, u32 arg1) {
    u32 temp_v0;

    temp_v0 = strlen((s32 *) arg0);
    if (arg1 < temp_v0) {
        arg0[arg1] = 0;
        M2C_FIELD(kb, s8 *, 0x4E) = 0;
    }
    return (s32) temp_v0;
}

static s32 backspace_all(char *buf, s32 n);
static s32 backspace_all(char *buf, s32 n) {
    char *src;
    if (n == 0) {
        return 0;
    }
    src = buf + n;
    *buf = 0;
    strcat(buf, src);
    M2C_FIELD(kb, s8 *, 0x4E) = 0;
    return n;
}

M2C_UNK strncpy(void *, s32, M2C_UNK);
s32 strncmp(const char *, const char *, s32);
extern char anon_309_003DE7E0[];
extern char anon_310_003DE7E8[];
extern char *roma_tbl[0xE8][3];
static s32 roma_ck_sub(s32 arg0, u8 *arg1);
static s32 roma_ck_sub(s32 arg0, u8 *arg1) {
    s32 i;
    s32 len;
    char **e;
    u8 buf[8];
    s32 c;
    u8 *d;
    char *val;
    s32 n;
    char *key;
    s32 k;
    u8 *s;

    len = strlen(arg1);
    if (len == 0) {
        return 0;
    }
    d = buf;
    for (s = arg1; *s != 0; s += 2) {
        c = *s;
        k = (c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0x100);
        if (k) {
            return 0;
        }
        *d = c;
        if (*d >= 'A' && *d <= 'Z') {
            *d = *d + 0x20;
        }
        d++;
    }
    *d = 0;
    n = strlen(buf);
    for (i = 0, e = roma_tbl[0]; i < 0xE8; i++, e += 3) {
        key = *e;
        if (n == strlen(key) && strncmp((char *)buf, key, n) == 0) {
            inbuf[M2C_FIELD(kb, u8 *, 0x4D) - len] = 0;
            val = roma_tbl[i][arg0 + 1];
            strcat((char *)inbuf, val);
            strcat((char *)inbuf, (char *)&inbuf[M2C_FIELD(kb, u8 *, 0x4D)]);
            if (strncmp((char *)arg1, (char *)(arg1 - 2), 2) == 0) {
                strncpy(&inbuf[M2C_FIELD(kb, u8 *, 0x4D) - len - 2], (s32)(arg0 == 0 ? anon_309_003DE7E0 : anon_310_003DE7E8), 2);
            }
            M2C_FIELD(kb, u8 *, 0x4D) -= (u8)(len - strlen(val));
            return 1;
        }
    }
    return 0;
}

static s32 roma_ck_sub(s32 arg0, u8 *arg1);
extern char *nn_tbl[2];
static void roma_ck(s32 arg0);
static void roma_ck(s32 arg0) {
    u8 buf[10];
    s32 n;
    s32 len;
    u8 pos;

    memset(buf, 0, 10);
    pos = M2C_FIELD(kb, u8 *, 0x4D);
    n = 8 - pos;
    if (n < 0) {
        n = 0;
    }
    len = 8 - n;
    strncpy(&buf[n], (s32)&inbuf[pos - len], len);
    if (roma_ck_sub(arg0, &buf[2]) == 0 && roma_ck_sub(arg0, &buf[4]) == 0 && roma_ck_sub(arg0, &buf[6]) == 0) {
        if (buf[4] == 'N' || buf[4] == 'n') {
            if (buf[6] == 'Y' || buf[6] == 'y') {
                return;
            }
            strncpy(&inbuf[M2C_FIELD(kb, u8 *, 0x4D) - 4], (s32)nn_tbl[arg0], 2);
        }
    }
}

static void han2zen2(void *arg0, void *arg1);
static void han2zen2(void *arg0, void *arg1) {
    u8 *src;
    u8 *dst;
    u8 c;

    src = arg0;
    dst = arg1;
    while ((c = *src++) != 0) {
        if (c >= 0x41 && c < 0x5B) {
            dst[0] = 0x82U;
            dst[1] = (u8) (c + 0x1F);
            dst += 2;
            src++;
        } else if (c >= 0x61 && c < 0x7B) {
            dst[0] = 0x82U;
            dst[1] = (u8) (c + 0x20);
            dst += 2;
            src++;
        } else {
            dst[0] = c;
            dst[1] = *src++;
            dst += 2;
        }
    }
    dst[0] = 0U;
}

s32 apiask_21_NextKouho(u8 *, u8 *);
M2C_UNK apiask_37_FirstHenkanToKata(u8 *, u8 *);
extern u8 kouho[];
extern u8 kouzoku[];
s32 strcmp(u8 *, s32 *);
static s32 kata_kouho_set(void);
static s32 kata_kouho_set(void) {
    s32 sp10[32];
    s32 temp_v0;

    strcpy(sp10, (s32) kouho);
    apiask_37_FirstHenkanToKata(kouho, kouzoku);
loop_1:
    M2C_FIELD(kb, s32 *, 0x58) = apiask_21_NextKouho(kouho, kouzoku);
    temp_v0 = strcmp(kouho, sp10);
    if (temp_v0 != 0) {
        if (M2C_FIELD(kb, s32 *, 0x58) != 0) {
            goto loop_1;
        }
    }
    return temp_v0;
}

static void cmd_mode_chg(void) {
    s32 cur;
    u8 mode;
    u32 flags;

    cur = inp_mode_get();
    mode = M2C_FIELD(kb, u8 *, 0x4F);
    if (cur == mode) {
        return;
    }

    switch (mode) {
    case 0:
    case 1:
        if (M2C_FIELD(kb, u8 *, 0x4A) & 0x2) {
            return;
        }
        M2C_FIELD(kb, u8 *, 0x4B) = (u8)(mode | 0x4);
        break;

    case 3:
        if (M2C_FIELD(kb, u8 *, 0x4A) & 0x5C) {
            return;
        }
        /* fall through */
    case 2:
        if (M2C_FIELD(kb, u8 *, 0x4A) & 0x20) {
            return;
        }
        flags = *(volatile u8 *)((u8 *)kb + 0x4B);
        M2C_FIELD(kb, u8 *, 0x4B) = (u8)(flags & 0x4);
        flags = *(volatile u8 *)((u8 *)kb + 0x4B);
        flags |= *(volatile u8 *)((u8 *)kb + 0x4F);
        M2C_FIELD(kb, u8 *, 0x4B) = (u8)flags;
        break;
    }

    kmj_kill();
    skb_kill();
    skb_exec();
}

static M2C_UNK inp_mode_set(M2C_UNK arg0);
static M2C_UNK inp_mode_set(M2C_UNK arg0);
static void cmd_mode_chg2(void) {
    s32 m = inp_mode_get();
    switch (m) {
    case 0:
        inp_mode_set(1);
        break;
    case 1:
        inp_mode_set(2);
        break;
    case 2:
        if (M2C_FIELD(kb, u8 *, 0x4A) & 0x5C) {
            return;
        }
        inp_mode_set(3);
        break;
    case 3:
        if (zenkaku_ck() == 0) {
            inp_mode_set(2);
        } else {
            inp_mode_set(0);
        }
        break;
    }
    kmj_kill();
    skb_kill();
    skb_exec();
}

static void zenkaku_chg();

static void cmd_zenkaku(void) {
    if (!(M2C_FIELD(kb, u8 *, 0x4A) & 2) && (zenkaku_ck() == 0)) {
        zenkaku_chg();
        inp_mode_set(0);
        skb_kill();
        skb_exec();
    }
}

extern u8 inbuf[];
static void cmd_hankaku(void) {
    if (!(M2C_FIELD(kb, u8 *, 0x4A) & 1) && (zenkaku_ck() != 0)) {
        if (*inbuf != 0) {
            cmd_kakutei_all();
        }
        zenkaku_chg();
        if (inp_mode_get() < 2) {
            inp_mode_set(3);
        }
        skb_kill();
        skb_exec();
    }
}

static void cmd_han_zen(void) {
    if (!(M2C_FIELD(kb, u8 *, 0x4A) & 3)) {
        if (zenkaku_ck() == 0) {
            zenkaku_chg();
            inp_mode_set(0);
        } else {
            if (*inbuf != 0) {
                cmd_kakutei_all();
            }
            zenkaku_chg();
            inp_mode_set(3);
        }
        if (M2C_FIELD(kb, u8 *, 0x51) != 0) {
            kmj_kill();
        }
        skb_kill();
        skb_exec();
    }
}

typedef long long s64;
typedef unsigned long long u64;
#define M2C_MACROS_H
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_LWL(expr) (expr)
#define M2C_FIRST3BYTES(expr) (expr)
#define M2C_UNALIGNED32(expr) (expr)
#define M2C_ERROR(desc) (0)
#define M2C_TRAP_IF(cond) (0)
#define M2C_BREAK() (0)
#define M2C_SYNC() (0)
#define M2C_DCACHE_CLEAN(addr) (0)
#define M2C_DCACHE_INVALIDATE(addr) (0)
#define M2C_DCACHE_CLEAN_INVALIDATE(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO_LOCKED(addr) (0)
#define M2C_ICACHE_INVALIDATE(addr) (0)
#define M2C_PREFETCH(addr) (0)
#define M2C_PREFETCH_STORE(addr) (0)
#define GLUE_F64(a, b) (0.0)
#define MULT_HI(a, b) (0)
#define MULTU_HI(a, b) (0)
#define DMULT_HI(a, b) (0)
#define DMULTU_HI(a, b) (0)
#define CLZ(x) (0)
#define REVERSE_BITS(x) (0)
#define ROTATE_RIGHT(x, shift) (0)
#define ARM_RRX(x, carry) (0)
#define BSWAP32(x) (0)
#define BSWAP16(x) (0)
#define BSWAP16X2(x) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#define M2C_MEMCPY_ALIGNED memcpy
#define M2C_MEMCPY_UNALIGNED memcpy
#define M2C_STRUCT_COPY memcpy
#define M2C_LOAD_SR() (0)
#define M2C_LOAD_GBR() (0)
#define M2C_LOAD_VBR() (0)
#define M2C_STORE_SR(a)
#define M2C_STORE_GBR(a)
#define M2C_STORE_VBR(a)
#define M2C_CMP_STR(a, b) (0)
#define M2C_TAS_B(a) (0)
extern void *kb;
static void cmd_exit(void) {
    M2C_FIELD(kb, s32 *, 4) = -1;
}

static s32 kata_kouho_set(void);
static s32 kata_kouho_set(void);
extern char *nn_tbl[2];
extern u8 nihongo[];
extern u8 zenpo[];
M2C_UNK apiask_19_Henkan(u8 *, u8 *, u8 *);
static M2C_UNK cmd_henkan(void);
static M2C_UNK cmd_henkan(void) {
    u8 *p;
    u8 c;
    u8 d;

    for (p = inbuf; *p != 0; p += 2) {
        c = *p;
        d = p[2];
        if (c == 'N' || c == 'n') {
            if (d != 'Y' && d != 'y') {
                strncpy(p, (s32)nn_tbl[p[1] - 1], 2);
            }
        }
    }
    han2zen2(inbuf, nihongo);
    M2C_FIELD(kb, s32 *, 0x5C) = apiask_19_Henkan(nihongo, kouho, kouzoku);
    kata_kouho_set();
    zenpo[0] = 0;
    M2C_FIELD(kb, s8 *, 0x4C) = 1;
}

extern u8 kouho[];
extern u8 kouzoku[];
M2C_UNK apiask_38_FirstHenkanToHira(u8 *, u8 *);
static void cmd_muhenkan();
static void cmd_muhenkan(void) {
    if (M2C_FIELD(kb, s32 *, 0x5C) > 1) {
        apiask_38_FirstHenkanToHira(kouho, kouzoku);
        kata_kouho_set();
        return;
    }
    if (M2C_FIELD(kb, s32 *, 0x58) == 1) {
        M2C_FIELD(kb, s32 *, 0x58) = apiask_21_NextKouho(kouho, kouzoku);
    }
}

M2C_UNK apiask_25_FirstKakutei(s32, u8 *, u8 *, u8 *, s16 *);
s32 apiask_35_PrevBunsetu(u8 *, u8 *);
s32 apiask_36_NextBunsetu(u8 *, u8 *);
extern u8 line[];
extern u8 zenpo[];
static void cmd_next_bun(void) {
    s16 sp1E;

    if ((M2C_FIELD(kb, u8 *, 0x4C) != 0) && (*kouzoku != 0)) {
        apiask_25_FirstKakutei(M2C_FIELD(kb, s32 *, 0x58), (void *)line, kouho, kouzoku, &sp1E);
        apiask_35_PrevBunsetu(kouho, kouzoku);
        M2C_FIELD(kb, s32 *, 0x5C) = apiask_36_NextBunsetu(kouho, kouzoku);
        kata_kouho_set();
        strcat((void *)zenpo, (void *)line);
    }
}

extern u8 line[];
extern u8 zenpo[];
static void cmd_prev_bun(void) {
    s16 sp2E;
    s32 temp_s0;
    s32 temp_v0;

    if ((M2C_FIELD(kb, u8 *, 0x4C) != 0) && (zenpo[0] != 0)) {
        apiask_25_FirstKakutei(M2C_FIELD(kb, s32 *, 0x58), line, kouho, kouzoku, &sp2E);
        apiask_35_PrevBunsetu(kouho, kouzoku);
        temp_v0 = apiask_35_PrevBunsetu(kouho, kouzoku);
        M2C_FIELD(kb, s32 *, 0x5C) = temp_v0;
        kata_kouho_set();
        if (temp_v0 != 0) {
            temp_s0 = strlen(zenpo);
            zenpo[temp_s0 - strlen(kouho)] = 0;
        }
    }
}

M2C_UNK apiask_24_AllKakutei(u8 *);
extern u8 nihongo[];
static void cmd_kakutei_all(void) {
    s32 temp_s0;

    if (*inbuf != 0) {
        han2zen2(inbuf, nihongo);
        if (M2C_FIELD(kb, u8 *, 0x4C) != 0) {
            apiask_24_AllKakutei(nihongo);
            M2C_FIELD(kb, u8 *, 0x4C) = 0U;
        }
        temp_s0 = insert((char *)basebuf, (char *)nihongo, M2C_FIELD(kb, u8 *, 0x50), M2C_FIELD(kb, s32 *, 0x18));
        memset((s32) inbuf, 0, 0x80);
        M2C_FIELD(kb, u8 *, 0x50) += (u8)temp_s0;
        M2C_FIELD(kb, s8 *, 0x4D) = 0;
        M2C_FIELD(kb, s8 *, 0x4E) = 0;
        kmj_kill();
    }
}

static void kmj_exec();

static void cmd_komoji(void) {
    if (M2C_FIELD(kb, u8 *, 0x4C) == 0) {
        if (inp_mode_get() < 2) {
            if (M2C_FIELD(kb, u8 *, 0x51) == 0) {
                kmj_exec();
                return;
            }
            kmj_kill();
            return;
        }
        cmd_input();
    }
}

static s32 dakuten_ck(u8 *arg0);
extern s32 ten_moji;
static void cmd_dakuten(void) {
    if (M2C_FIELD(kb, u8 *, 0x4C) == 0) {
        if (inp_mode_get() > 1) {
            cmd_input();
            return;
        }
        if (dakuten_ck((u8 *) ten_moji) == 0) {
            cmd_input();
            return;
        }
        kmj_kill();
    }
}

extern s32 maru_moji;
static void cmd_handakuten(void) {
    if (M2C_FIELD(kb, u8 *, 0x4C) == 0) {
        if (inp_mode_get() > 1) {
            cmd_input();
            return;
        }
        if (dakuten_ck((u8 *) maru_moji) == 0) {
            cmd_input();
            return;
        }
        kmj_kill();
    }
}

s32 letlenU(u8 *arg0, s32 arg1);
static void cmd_delete(void) {
    u8 *var_s0;
    s32 var_s1;
    u32 var_s2;
    u8 *temp_a0;

    if (M2C_FIELD(kb, u8 *, 0x4C) == 0) {
        if (*inbuf != 0) {
            var_s2 = M2C_FIELD(kb, u8 *, 0x4D);
            var_s0 = inbuf;
            var_s1 = 2;
        } else {
            var_s2 = M2C_FIELD(kb, u8 *, 0x50);
            var_s0 = basebuf;
            var_s1 = letlenU(basebuf, var_s2);
        }
        if ((var_s2 < strlen((char *) var_s0)) && (var_s1 != 0)) {
            temp_a0 = &var_s0[var_s2];
            *temp_a0 = 0;
            strcat((char *)temp_a0, (char *)&temp_a0[var_s1]);
            M2C_FIELD(kb, s8 *, 0x4E) = 0;
            kmj_kill();
        }
    }
}

static s32 letlenB(u8 *arg0, s32 arg1);
s32 apiask_20_PrevKouho(M2C_UNK *, M2C_UNK *);
static void cmd_backspace(s32 arg0) {
    u8 *k;
    u8 *p;
    u8 *q;
    u8 *buf;
    s32 n;
    s32 pos;
    u8 *buf2;

    k = kb;
    p = k + 0x4C;
    if (*p == 0) {
        if (*inbuf != 0) {
            buf2 = inbuf;
            pos = k[0x4D];
            if (pos == 0) {
                return;
            }
            q = &buf2[pos];
            q[-2] = 0;
            strcat((char *)buf2, (char *)q);
            M2C_FIELD(kb, u8 *, 0x4D) -= 2;
        } else {
            pos = k[0x50];
            buf = basebuf;
            if (pos == 0) {
                return;
            }
            n = letlenB(buf, pos);
            q = &buf[pos];
            *(q - n) = 0;
            strcat((char *)buf, (char *)q);
            M2C_FIELD(kb, u8 *, 0x50) -= (u8)n;
        }
        M2C_FIELD(kb, s8 *, 0x4E) = 0;
        kmj_kill();
        return;
    }
    if (arg0 == 0) {
        M2C_FIELD(kb, s32 *, 0x58) = apiask_20_PrevKouho((s32 *)kouho, (s32 *)kouzoku);
        return;
    }
    *p = 0;
    M2C_FIELD(kb, s8 *, 0x4E) = 0;
}

void kbd_input_sub(void);
void skb_input_sub(void);
static void cmd_input(void) {
    if (M2C_FIELD(kb, u8 *, 0x49) != 0) {
        skb_input_sub();
        return;
    }
    kbd_input_sub();
}

extern char *kbd_zen_dat[10];
extern char *kbd_han_moji[];
extern char *num_tbl;
extern char anon_1529[];
char *strchr(const char *, s32);
static void roma_ck(s32 arg0);
void kbd_input_sub(void) {
    u8 buf[3];
    s32 m;
    s32 mode;
    s32 r;
    u8 shift;
    u8 key;
    s32 c;
    s32 f;
    u8 flags;

    if (M2C_FIELD(kb, u8 *, 0x4C) != 0) {
        cmd_kakutei_all();
    }
    shift = shift_key_ck() ? 1 : 0;
    key = M2C_FIELD(kb, u8 *, 0x53);
    if (key == 0x87) {
        key = 0;
    }
    if (key == 0x89) {
        key = 1;
    }
    m = mode = inp_mode_get();
    if (zenkaku_ck() != 0) {
        if (kanainp_ck() == 0) {
            if (m < 2) {
                m = 4;
            }
        }
        strncpy(buf, (s32)(kbd_zen_dat[m + shift * 5] + key * 2), 2);
        if (m == 4) {
            f = (buf[0] >= 0x41 && buf[0] < 0x5B) || (buf[0] >= 0x61 && buf[0] < 0x7B);
            if (f) {
                buf[1] = mode + 1;
            }
        }
        buf[2] = 0;
        if (strncmp((char *)buf, anon_1529, 2) == 0) {
            return;
        }
        r = M2C_FIELD(kb, u8 *, 0x4D); r = insert((char *)inbuf, (char *)buf, r, 0x26);
        M2C_FIELD(kb, u8 *, 0x4D) += (u8)r;
        if (m == 4) {
            roma_ck(mode);
        }
    } else {
        if (m < 2) {
            return;
        }
        c = (u8)kbd_han_moji[m + shift * 2 - 2][key];
        strchr(num_tbl, c);
        if (M2C_FIELD(kb, u8 *, 0x4A) & 4) {
            if (c < 0x30 || c > 0x39) {
                return;
            }
        }
        if (M2C_FIELD(kb, u8 *, 0x4A) & 8) {
            if (!((c >= 0x30 && c <= 0x39) || c == 0x2D)) {
                return;
            }
        }
        if (M2C_FIELD(kb, u8 *, 0x4A) & 0x10) {
            if (!((c >= 0x30 && c <= 0x39) || (c >= 0x41 && c <= 0x5A))) {
                return;
            }
        }
        if (M2C_FIELD(kb, u8 *, 0x4A) & 0x40) {
            if (!((c >= 0x30 && c <= 0x39) || c == 0x2D || c == 0x2A || c == 0x23)) {
                return;
            }
        }
        buf[0] = c;
        buf[1] = 0;
        r = insert((char *)basebuf, (char *)buf, M2C_FIELD(kb, u8 *, 0x50), M2C_FIELD(kb, s32 *, 0x18));
        M2C_FIELD(kb, u8 *, 0x50) += (u8)r;
    }
    if (r != 0) {
        M2C_FIELD(kb, u8 *, 0x4E) = 0;
    }
    kmj_kill();
}

extern char *skb_zen_moji[4];
extern char *skb_han_moji[2];
extern u8 *ko_moji;
void skb_input_sub(void) {
    u8 buf[3];
    s32 m;
    s32 r;
    s32 c;

    if (M2C_FIELD(kb, u8 *, 0x4C) != 0) {
        cmd_kakutei_all();
    }
    m = inp_mode_get();
    if (zenkaku_ck() != 0) {
        strncpy(buf, (s32)(skb_zen_moji[m] + (M2C_FIELD(kb, u8 *, 0x4F) - 10) * 2), 2);
        buf[2] = 0;
        if (strncmp((char *)buf, anon_1529, 2) == 0) {
            goto base;
        }
        r = M2C_FIELD(kb, u8 *, 0x4D);
        r = insert((char *)inbuf, (char *)buf, r, 0x26);
        M2C_FIELD(kb, u8 *, 0x4D) += (u8)r;
        if (M2C_FIELD(kb, u8 *, 0x51) != 0) {
            dakuten_ck(ko_moji);
        }
    } else {
        if (m < 2) {
            return;
        }
        c = (u8)skb_han_moji[m - 2][M2C_FIELD(kb, u8 *, 0x4F) - 10];
        strchr(num_tbl, c);
        if (M2C_FIELD(kb, u8 *, 0x4A) & 4) {
            if (c < 0x30 || c > 0x39) {
                return;
            }
        }
        if (M2C_FIELD(kb, u8 *, 0x4A) & 8) {
            if (!((c >= 0x30 && c <= 0x39) || c == 0x2D)) {
                return;
            }
        }
        if (M2C_FIELD(kb, u8 *, 0x4A) & 0x10) {
            if (!((c >= 0x30 && c <= 0x39) || (c >= 0x41 && c <= 0x5A))) {
                return;
            }
        }
        if (M2C_FIELD(kb, u8 *, 0x4A) & 0x40) {
            if (!((c >= 0x30 && c <= 0x39) || c == 0x2D || c == 0x2A || c == 0x23)) {
                return;
            }
        }
        buf[0] = c;
        buf[1] = 0;
base:
        r = insert((char *)basebuf, (char *)buf, M2C_FIELD(kb, u8 *, 0x50), M2C_FIELD(kb, s32 *, 0x18));
        M2C_FIELD(kb, u8 *, 0x50) += (u8)r;
    }
    if (r != 0) {
        M2C_FIELD(kb, u8 *, 0x4E) = 0;
    }
    kmj_kill();
}

extern u8 inbuf[];
static void key_enter(void) {
    if (inbuf[0] != 0) {
        cmd_kakutei_all();
        return;
    }
    M2C_FIELD(kb, s32 *, 4) = 1;
}

static void key_esc(void) {
    if (M2C_FIELD(kb, u8 *, 0x4C) != 0) {
        M2C_FIELD(kb, u8 *, 0x4C) = 0U;
        M2C_FIELD(kb, s8 *, 0x4E) = 0;
        return;
    }
    if (*inbuf != 0) {
        M2C_FIELD(kb, s8 *, 0x4E) = 0;
        M2C_FIELD(kb, s8 *, 0x4D) = 0;
        memset((s32) inbuf, 0, 0x80);
        return;
    }
    M2C_FIELD(kb, s32 *, 4) = -1;
}

static void key_backspace(void) {
    u8 *p;
    if (M2C_FIELD(kb, u8 *, 0x4C) != 0 || ctrl_key_ck() == 0) {
        cmd_backspace(1);
        Sound_Heart_SYSTEM(0, 0x9C);
    } else if (*inbuf != 0) {
        p = (u8 *)kb;
        M2C_FIELD(kb, u8 *, 0x4D) -= (u8)backspace_all((char *)inbuf, p[0x4D]);
    } else {
        p = (u8 *)kb;
        M2C_FIELD(kb, u8 *, 0x50) -= (u8)backspace_all((char *)basebuf, p[0x50]);
    }
}

extern u8 kouho[];
extern u8 kouzoku[];
static void key_space(s32 arg0) {
    if (M2C_FIELD(kb, u8 *, 0x4C) == 0) {
        if (*inbuf == 0) {
            if (arg0 == 0) {
                cmd_input();
            }
        } else {
            cmd_henkan();
        }
    } else {
        M2C_FIELD(kb, s32 *, 0x58) = apiask_21_NextKouho(kouho, kouzoku);
    }
}

static void key_dakuten(void) {
    if (M2C_FIELD(kb, u8 *, 0x4C) == 0) {
        if (kanainp_ck() != 0) {
            cmd_dakuten();
            return;
        }
        cmd_input();
    }
}

static void key_handakuten(void) {
    if (M2C_FIELD(kb, u8 *, 0x4C) == 0) {
        if (kanainp_ck() != 0) {
            cmd_handakuten();
            return;
        }
        cmd_input();
    }
}

static void key_han_zen(void) {
    if (!(M2C_FIELD(kb, u8 *, 0x4A) & 3)) {
        if (zenkaku_ck() == 0) {
            zenkaku_chg();
            inp_mode_set(0);
            kbd_kill();
            kbd_exec();
            return;
        }
        if (*inbuf != 0) {
            cmd_kakutei_all();
        }
        zenkaku_chg();
        inp_mode_set(3);
        kbd_kill();
        kbd_exec();
    }
}

static void key_eisuu(void) {
    s32 temp_s0;

    temp_s0 = inp_mode_get();
    if (zenkaku_ck() == 0) {
        if ((shift_key_ck() != 0) && !(M2C_FIELD(kb, u8 *, 0x4A) & 0x20)) {
            if (temp_s0 == 3) {
                inp_mode_set(2);
            } else {
                inp_mode_set(3);
            }
            goto block_13;
        }
    } else if (shift_key_ck() == 0) {
        if (temp_s0 < 2) {
            inp_mode_set(3);
            goto block_13;
        }
    } else {
        if (temp_s0 == 3) {
            inp_mode_set(2);
        } else {
            inp_mode_set(3);
        }
block_13:
        kbd_kill();
        kbd_exec();
    }
}

static void key_f1(void) {
    switch (inp_mode_get()) {
    case 0:
        inp_mode_set(1);
        break;
    case 1:
        if (kanainp_ck() == 0) {
            inp_mode_set(0);
            kanainp_chg();
        } else {
            inp_mode_set(2);
        }
        break;
    case 2:
        if (M2C_FIELD(kb, u8 *, 0x4A) & 0x5C) {
            return;
        }
        inp_mode_set(3);
        break;
    case 3:
        if (zenkaku_ck() == 0) {
            inp_mode_set(2);
        } else {
            inp_mode_set(0);
            kanainp_clr();
        }
        break;
    }
    kbd_kill();
    kbd_exec();
}

static void key_f2(void) {
    switch (inp_mode_get()) {
    case 0:
        if (kanainp_ck() == 0) {
            inp_mode_set(3);
        } else {
            inp_mode_set(1);
            kanainp_chg();
        }
        break;
    case 1:
        inp_mode_set(0);
        break;
    case 2:
        if (M2C_FIELD(kb, u8 *, 0x4A) & 0x5C) {
            return;
        }
        if (zenkaku_ck() == 0) {
            inp_mode_set(3);
        } else {
            inp_mode_set(1);
            kanainp_set();
        }
        break;
    case 3:
        inp_mode_set(2);
        break;
    }
    kbd_kill();
    kbd_exec();
}

s32 apiask_33_LongerKouho(u8 *, u8 *);
static void key_f6(void) {
    s32 var_v0;

    if ((zenkaku_ck() != 0) && (*inbuf != 0)) {
        if (M2C_FIELD(kb, u8 *, 0x4C) == 0) {
            cmd_henkan();
            var_v0 = apiask_33_LongerKouho(kouho, kouzoku);
            if (var_v0 != 0) {
                do {
                    M2C_FIELD(kb, s32 *, 0x5C) = var_v0;
                    var_v0 = apiask_33_LongerKouho(kouho, kouzoku);
                } while (var_v0 != 0);
            }
        }
        cmd_muhenkan();
    }
}

static void key_f7(void) {
    s32 var_v0;

    if ((zenkaku_ck() != 0) && (*inbuf != 0)) {
        if (M2C_FIELD(kb, u8 *, 0x4C) == 0) {
            cmd_henkan();
            var_v0 = apiask_33_LongerKouho(kouho, kouzoku);
            if (var_v0 != 0) {
                do {
                    M2C_FIELD(kb, s32 *, 0x5C) = var_v0;
                    var_v0 = apiask_33_LongerKouho(kouho, kouzoku);
                } while (var_v0 != 0);
            }
        }
        apiask_37_FirstHenkanToKata(kouho, kouzoku);
        kata_kouho_set();
    }
}

static void key_home(void) {
    if ((M2C_FIELD(kb, u8 *, 0x4C) == 0) && (inbuf[0] == 0) && (M2C_FIELD(kb, u8 *, 0x50) != 0)) {
        M2C_FIELD(kb, u8 *, 0x50) = 0U;
        M2C_FIELD(kb, s8 *, 0x4E) = 0;
    }
}

static s32 delete_all(u8 *arg0, u32 arg1);
static void key_delete(void) {
    if (M2C_FIELD(kb, u8 *, 0x4C) == 0) {
        if (ctrl_key_ck() == 0) {
            cmd_delete();
            return;
        }
        if (*inbuf != 0) {
            delete_all(inbuf, M2C_FIELD(kb, u8 *, 0x4D));
            return;
        }
        delete_all(basebuf, M2C_FIELD(kb, u8 *, 0x50));
    }
}

static void key_end(void) {
    s32 temp_v0;

    if ((M2C_FIELD(kb, u8 *, 0x4C) == 0) && (*inbuf == 0)) {
        temp_v0 = strlen((s32 *) basebuf);
        if (M2C_FIELD(kb, u8 *, 0x50) != temp_v0) {
            M2C_FIELD(kb, u8 *, 0x50) = (u8) temp_v0;
            M2C_FIELD(kb, s8 *, 0x4E) = 0;
        }
    }
}

static void key_r_cursor(void) {
    s32 temp_v0;
    u32 var_v0;
    u8 temp_s0;
    u8 temp_s0_2;

    if (M2C_FIELD(kb, u8 *, 0x4C) == 0) {
        if (*inbuf != 0) {
            temp_s0 = M2C_FIELD(kb, u8 *, 0x4D);
            if ((u32)temp_s0 < (u32)strlen((s32 *) inbuf)) {
                if (ctrl_key_ck() == 0) {
                    var_v0 = M2C_FIELD(kb, u8 *, 0x4D) + 2;
                    M2C_FIELD(kb, s8 *, 0x4D) = (s8) var_v0;
                } else {
                    var_v0 = strlen((s32 *) inbuf);
                    M2C_FIELD(kb, s8 *, 0x4D) = (s8) var_v0;
                }
                M2C_FIELD(kb, s8 *, 0x4E) = 0;
            }
        } else {
            temp_s0_2 = M2C_FIELD(kb, u8 *, 0x50);
            if ((u32)temp_s0_2 < (u32)strlen((s32 *) basebuf)) {
                if (ctrl_key_ck() == 0) {
                    u8 len = letlenU(basebuf, M2C_FIELD(kb, u8 *, 0x50));
                    M2C_FIELD(kb, u8 *, 0x50) += len;
                } else {
                    var_v0 = strlen((s32 *) basebuf);
                    M2C_FIELD(kb, s8 *, 0x50) = (s8) var_v0;
                }
                M2C_FIELD(kb, s8 *, 0x4E) = 0;
            }
        }
        kmj_kill();
        return;
    }
    temp_v0 = apiask_33_LongerKouho(kouho, kouzoku);
    if (temp_v0 > 0) {
        M2C_FIELD(kb, s32 *, 0x5C) = temp_v0;
        kata_kouho_set();
    }
}

s32 apiask_34_ShorterKouho(u8 *, u8 *);
static void key_l_cursor(void) {
    s32 temp_v0;

    if (M2C_FIELD(kb, u8 *, 0x4C) == 0) {
        if (*inbuf != 0) {
            if (M2C_FIELD(kb, u8 *, 0x4D) != 0) {
                if (ctrl_key_ck() == 0) {
                    M2C_FIELD(kb, u8 *, 0x4D) -= 2;
                } else {
                    M2C_FIELD(kb, u8 *, 0x4D) = 0U;
                }
                M2C_FIELD(kb, s8 *, 0x4E) = 0;
                goto block_12;
            }
        } else if (M2C_FIELD(kb, u8 *, 0x50) != 0) {
            if (ctrl_key_ck() == 0) {
                M2C_FIELD(kb, u8 *, 0x50) -= (letlenB(basebuf, M2C_FIELD(kb, u8 *, 0x50)) & 0xFF);
            } else {
                M2C_FIELD(kb, u8 *, 0x50) = 0U;
            }
            M2C_FIELD(kb, s8 *, 0x4E) = 0;
block_12:;
        }
        kmj_kill();
        return;
    }
    temp_v0 = apiask_34_ShorterKouho(kouho, kouzoku);
    if (temp_v0 > 0) {
        M2C_FIELD(kb, s32 *, 0x5C) = temp_v0;
        kata_kouho_set();
    }
}

static void key_kata_hira(void) {
    if (zenkaku_ck() != 0) {
        if (alt_key_ck() != 0) {
            kanainp_chg();
        } else if ((shift_key_ck() != 0) && (inp_mode_get() != 1)) {
            inp_mode_set(1);
        } else if (inp_mode_get() != 0) {
            inp_mode_set(0);
        }
        kbd_kill();
        kbd_exec();
    }
}

static M2C_UNK cmd_henkan(void);
extern u8 kouho[];
extern u8 kouzoku[];
static void key_henkan(void) {
    if (M2C_FIELD(kb, u8 *, 0x4C) == 0) {
        if (inbuf[0] != 0) {
            cmd_henkan();
        }
    } else {
        M2C_FIELD(kb, s32 *, 0x58) = apiask_20_PrevKouho((void *)kouho, (void *)kouzoku);
    }
}

static void cmd_muhenkan();
static void key_muhenkan(void) {
    if ((zenkaku_ck() != 0) && (inbuf[0] != 0)) {
        if (M2C_FIELD(kb, u8 *, 0x4C) == 0) {
            cmd_kakutei_all();
            return;
        }
        cmd_muhenkan();
    }
}

void nfSetScale(f32, f32);
void nfSetColor(s32);
void nfDisp(u8 *, f32, f32, f32);
extern u8 anon_1976[];
static void disp_input(void) {
    u8 buf[0x20];
    u8 buf2[0x80];
    void *k;
    s32 v;
    s32 n;
    s32 i;
    u32 s0;
    extern char *strcpy(void *, void *);
    s32 s1;

    nfSetScale(1.0f, 1.0f);
    k = kb;
    if (M2C_FIELD(k, u8 *, 0x4C) == 0) {
        v = M2C_FIELD(k, u8 *, 0x50) + M2C_FIELD(k, u8 *, 0x4D) - M2C_FIELD(k, s32 *, 0x1C);
    } else {
        v = M2C_FIELD(k, u8 *, 0x50) + strlen(zenpo) - M2C_FIELD(k, s32 *, 0x1C);
    }
    if (v < 2) {
        M2C_FIELD(kb, s32 *, 0x1C) += v - 6;
        if (M2C_FIELD(kb, s32 *, 0x1C) < 0) {
            M2C_FIELD(kb, s32 *, 0x1C) = 0;
        }
    }
    k = kb;
    if (M2C_FIELD(k, u8 *, 0x4C) == 0) {
        v = M2C_FIELD(k, u8 *, 0x50) + M2C_FIELD(k, u8 *, 0x4D) - M2C_FIELD(k, s32 *, 0x1C);
    } else {
        v = M2C_FIELD(k, u8 *, 0x50) + strlen(zenpo) + strlen(kouho) - M2C_FIELD(k, s32 *, 0x1C);
    }
    if (v > 0x1C) {
        M2C_FIELD(kb, s32 *, 0x1C) += v - 0x18;
    }
    if ((u32)strlen(basebuf) > (u32)M2C_FIELD(kb, s32 *, 0x1C)) {
        if (M2C_FIELD(kb, s32 *, 0x1C) > 0 && letlenU(basebuf, M2C_FIELD(kb, s32 *, 0x1C)) < 0) {
            M2C_FIELD(kb, s32 *, 0x1C) -= 1;
        }
        strncpy(buf, (s32)(basebuf + M2C_FIELD(kb, s32 *, 0x1C)), 0x1E);
        buf[0x1E] = 0;
        if ((M2C_FIELD(kb, s32 *, 8) & ~0x80) == 2) {
            n = strlen(buf);
            for (i = 0; i < n; i++) {
                buf[i] = '*';
            }
        }
        if (M2C_FIELD(kb, s32 *, 8) & 0x80) {
            nfSetColor(0);
        } else {
            nfSetColor(0x12);
        }
        if (strlen(buf) == 0x1E && letlenU(buf, 0x1D) == 2) {
            buf[0x1D] = 0;
        }
        nfDisp(buf, (f32)M2C_FIELD(kb, s32 *, 0xC), (f32)M2C_FIELD(kb, s32 *, 0x10), 1235.2f);
    }
    M2C_FIELD(kb, u8 *, 0x4E) += 1;
    if (inbuf[0] != 0) {
        s1 = M2C_FIELD(kb, u8 *, 0x50) - M2C_FIELD(kb, s32 *, 0x1C);
        if (s1 < 0) {
            s0 = M2C_FIELD(kb, s32 *, 0x1C) - M2C_FIELD(kb, u8 *, 0x50);
            s1 = 0;
        } else {
            s0 = 0;
        }
        if (M2C_FIELD(kb, u8 *, 0x4C) == 0) {
            han2zen2(inbuf, buf2);
            if (s0 < (u32)strlen(buf2)) {
                strncpy(buf, (s32)(buf2 + s0), 0x1E - s1);
                buf[0x1E - s1] = 0;
                nfSetColor(0x13);
                if (letlenU(buf, 0x1D - s1) == 2) {
                    buf[0x1D - s1] = 0;
                }
                nfDisp(buf, (f32)(M2C_FIELD(kb, s32 *, 0xC) + s1 * 12), (f32)M2C_FIELD(kb, s32 *, 0x10), 1235.1f);
            }
        } else {
            if (s0 < (u32)strlen(zenpo)) {
                strcpy(buf, zenpo + s0);
                nfSetColor(0x13);
                nfDisp(buf, (f32)(M2C_FIELD(kb, s32 *, 0xC) + s1 * 12), (f32)M2C_FIELD(kb, s32 *, 0x10), 1235.1f);
                s1 += strlen(buf);
                s0 = 0;
            }
            if (s0 < (u32)strlen(kouho)) {
                strncpy(buf, (s32)(kouho + s0), 0x1E - s1);
                buf[0x1E - s1] = 0;
                nfSetColor(0x14);
                if (letlenU(buf, 0x1D - s1) == 2) {
                    buf[0x1D - s1] = 0;
                }
                nfDisp(buf, (f32)(M2C_FIELD(kb, s32 *, 0xC) + s1 * 12), (f32)M2C_FIELD(kb, s32 *, 0x10), 1235.1f);
                s1 += strlen(buf);
            }
            if (s1 < 0x1E) {
                strncpy(buf, (s32)kouzoku, 0x1E - s1);
                buf[0x1E - s1] = 0;
                nfSetColor(0x13);
                if (letlenU(buf, 0x1D - s1) == 2) {
                    buf[0x1D - s1] = 0;
                }
                nfDisp(buf, (f32)(M2C_FIELD(kb, s32 *, 0xC) + s1 * 12), (f32)M2C_FIELD(kb, s32 *, 0x10), 1235.1f);
            }
        }
    }
    if (M2C_FIELD(kb, u8 *, 0x4C) == 0 && !(M2C_FIELD(kb, u8 *, 0x4E) & 0x20)) {
        if (M2C_FIELD(kb, s32 *, 8) & 0x80) {
            nfSetColor(0);
        } else {
            nfSetColor(2);
        }
        { f32 sy = 1.0f; nfSetScale(0.2f, sy); }
        nfDisp(anon_1976, (f32)(M2C_FIELD(kb, s32 *, 0xC) + (M2C_FIELD(kb, u8 *, 0x50) + M2C_FIELD(kb, u8 *, 0x4D) - M2C_FIELD(kb, s32 *, 0x1C)) * 12), (f32)M2C_FIELD(kb, s32 *, 0x10), 1235.0f);
        nfSetScale(1.0f, 1.0f);
    }
}

static void tk_eff_mv();
static void tk_eff_mv();
static void tk_eff_mv_cursor(PLW *arg0);
extern s16 csr_pos_tbl[];
static M2C_UNK skb_exec(void) {
    void *e;
    s32 idx;
    s32 n;
    f32 y;

    e = tk_eff_set(1, inp_mode_get(), tk_eff_mv);
    M2C_FIELD(e, void **, 0x14) = kb;
    M2C_FIELD(e, f32 *, 0x38) = 105.0f;
    M2C_FIELD(kb, void **, 0x20) = e;
    e = tk_eff_set(1, 0x35, tk_eff_mv);
    M2C_FIELD(e, void **, 0x14) = kb;
    idx = zenkaku_ck() == 0 ? 0x47 : 4;
    M2C_FIELD(e, f32 *, 0x30) = (f32)csr_pos_tbl[idx * 2];
    M2C_FIELD(e, f32 *, 0x34) = (y = 30.0f) + (f32)csr_pos_tbl[idx * 2 + 1];
    M2C_FIELD(e, f32 *, 0x38) = 105.2f;
    M2C_FIELD(kb, void **, 0x2C) = e;
    e = tk_eff_set(1, 0x35, tk_eff_mv);
    M2C_FIELD(e, void **, 0x14) = kb;
    idx = inp_mode_get();
    M2C_FIELD(e, f32 *, 0x30) = (f32)csr_pos_tbl[idx * 2];
    M2C_FIELD(e, f32 *, 0x34) = 30.0f + (f32)csr_pos_tbl[idx * 2 + 1];
    M2C_FIELD(e, f32 *, 0x38) = 105.2f;
    M2C_FIELD(e, s32 *, 0x28) |= 0x10;
    M2C_FIELD(e, f32 *, 0x48) = 2.0f;
    M2C_FIELD(e, f32 *, 0x50) = 1.0f;
    M2C_FIELD(e, f32 *, 0x4C) = 1.0f;
    M2C_FIELD(kb, void **, 0x30) = e;
    switch (M2C_FIELD(kb, u8 *, 0x4F)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 0x26:
        n = 5;
        break;
    case 0x48:
        n = 6;
        break;
    case 0x45:
    case 0x46:
    case 0x49:
        n = 0x19;
        break;
    default:
        n = 4;
        break;
    }
    e = tk_eff_set(1, n, tk_eff_mv_cursor);
    M2C_FIELD(e, void **, 0x14) = kb;
    M2C_FIELD(e, f32 *, 0x30) = (f32)csr_pos_tbl[M2C_FIELD(kb, u8 *, 0x4F) * 2];
    M2C_FIELD(e, f32 *, 0x34) = 30.0f + (f32)csr_pos_tbl[M2C_FIELD(kb, u8 *, 0x4F) * 2 + 1];
    M2C_FIELD(e, f32 *, 0x38) = 105.2f;
    M2C_FIELD(kb, void **, 0x24) = e;
    M2C_FIELD(kb, s8 *, 0x49) = 1;
    return (s32)e;
}

static void skb_kill(void) {
    tk_eff_release(M2C_FIELD(kb, s32 *, 0x20));
    tk_eff_release(M2C_FIELD(kb, s32 *, 0x24));
    tk_eff_release(M2C_FIELD(kb, s32 *, 0x2C));
    tk_eff_release(M2C_FIELD(kb, s32 *, 0x30));
    M2C_FIELD(kb, s8 *, 0x49) = 0;
}

extern s16 csr_pos_tbl[];
static void kmj_exec();
static void kmj_exec(void) {
    void *temp_v0;

    temp_v0 = (void *) (tk_eff_set(1, 0x35, (s32 *) tk_eff_mv));
    M2C_FIELD(temp_v0, void **, 0x14) = (void *) kb;
    M2C_FIELD(temp_v0, f32 *, 0x30) = (f32) csr_pos_tbl[76];
    M2C_FIELD(temp_v0, f32 *, 0x34) = (f32) (30.0f + (f32) csr_pos_tbl[77]);
    M2C_FIELD(temp_v0, s32 *, 0x28) = (s32) (M2C_FIELD(temp_v0, s32 *, 0x28) | 0x10);
    M2C_FIELD(temp_v0, s32 *, 0x48) = 0x40000000;
    M2C_FIELD(temp_v0, s32 *, 0x50) = 0x3F800000;
    M2C_FIELD(temp_v0, s32 *, 0x4C) = 0x3F800000;
    M2C_FIELD(kb, void **, 0x34) = temp_v0;
    M2C_FIELD(kb, s8 *, 0x51) = 1;
}

static void kmj_kill(void) {
    if (M2C_FIELD(kb, u8 *, 0x51) != 0) {
        tk_eff_release(M2C_FIELD(kb, s32 *, 0x34));
    }
    M2C_FIELD(kb, u8 *, 0x51) = 0U;
}

static void kbd_exec(void) {
    s32 mode;
    void *temp_v0;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;

    temp_v0 = tk_eff_set(1, (zenkaku_ck() == 0) ? 0x2C : 0x2D, (void *) tk_eff_mv);
    M2C_FIELD(temp_v0, void **, 0x14) = (void *) kb;
    M2C_FIELD(temp_v0, s32 *, 0x38) = 0x40A00000;
    M2C_FIELD(kb, void **, 0x2C) = temp_v0;
    mode = inp_mode_get();
    temp_v0_3 = tk_eff_set(1, mode + 0x2E, (void *) tk_eff_mv);
    M2C_FIELD(temp_v0_3, void **, 0x14) = (void *) kb;
    M2C_FIELD(temp_v0_3, s32 *, 0x38) = 0x40A00000;
    M2C_FIELD(kb, void **, 0x30) = temp_v0_3;
    if (mode < 2) {
        temp_v0_4 = tk_eff_set(1, (kanainp_ck() == 0) ? 0x32 : 0x33, (void *) tk_eff_mv);
        M2C_FIELD(temp_v0_4, void **, 0x14) = (void *) kb;
        M2C_FIELD(temp_v0_4, s32 *, 0x38) = 0x40A00000;
        M2C_FIELD(kb, void **, 0x34) = temp_v0_4;
    } else {
        M2C_FIELD(kb, void **, 0x34) = 0;
    }
    temp_v0_5 = tk_eff_set(1, 0x34, (void *) tk_eff_mv);
    M2C_FIELD(temp_v0_5, void **, 0x14) = (void *) kb;
    M2C_FIELD(temp_v0_5, s32 *, 0x38) = 0x4099999A;
    M2C_FIELD(kb, void **, 0x38) = temp_v0_5;
}

static void kbd_kill(void) {
    s32 temp_a0;

    tk_eff_release(M2C_FIELD(kb, s32 *, 0x2C));
    tk_eff_release(M2C_FIELD(kb, s32 *, 0x30));
    temp_a0 = M2C_FIELD(kb, s32 *, 0x34);
    if (temp_a0 != 0) {
        tk_eff_release(temp_a0);
    }
    tk_eff_release(M2C_FIELD(kb, s32 *, 0x38));
}

static void tk_eff_mv(void) {
    if (M2C_FIELD(kb, s32 *, 4) != 0) {
        tk_eff_release();
    }
}

static void tk_eff_mv_window(void *arg0) {
    s32 temp_a1;

    M2C_FIELD(arg0, f32 *, 0x30) = (f32) (M2C_FIELD(kb, s32 *, 0xC) - 0x90);
    temp_a1 = M2C_FIELD(kb, s32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) (0xE4 - temp_a1);
    if (M2C_FIELD(kb, s32 *, 4) != 0) {
        tk_eff_release();
    }
}

f32 flSin(f32);
static void tk_eff_mv_cursor(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 += 1;
        arg0->timer = 0;
        break;
    case 1:
        arg0->timer += 1;
        break;
    }
    arg0->disp_flags |= 0x20;
    arg0->alpha = 0.5 + 0.5 * flSin((3.1415927f * ((360.0f * (f32)(arg0->timer << 0xB)) / 65536.0f)) / 180.0f);
    if (M2C_FIELD(kb, s32 *, 4) != 0) {
        tk_eff_release(arg0);
    }
}

static void comkan_init(void) {
    apiask_28_OpenDic();
}
