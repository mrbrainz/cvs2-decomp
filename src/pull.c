#include "common.h"
#include "plw.h"
#include "m2c.h"
void Push_work(void *p);

extern u8 Global_work[];
extern u8 Work_chain_ctr[];
extern u8 Work_chain_end[];
extern u8 Work_chain_top[];
extern s16 Work_free_ctr;
extern void *Work_free_end;
extern void *Work_free_top;
void Work_init(void);
void Work_init(void) {
    s32 i;
    u8 *p;
    s32 *a0;
    s32 *a1;
    s16 *a2;
    s32 a3;

    Work_free_top = (void *)Global_work;
    Work_free_end = (void *)(Global_work + 0x10000 + 0x75C0);
    p = Global_work;
    i = 0;
    do {
        memset((s32)p, 0, 0x140);
        if (i + 1 != 0x12C) {
            M2C_FIELD(p, void **, 8) = (void *)(Global_work + ((i + 1) * 0x140));
        }
        i++;
        p += 0x140;
    } while (i < 0x12C);
    a0 = (s32 *)Work_chain_top;
    a1 = (s32 *)Work_chain_end;
    a2 = (s16 *)Work_chain_ctr;
    a3 = 0;
    do {
        *a0 = 0;
        *a1 = 0;
        a3++;
        *a2 = 0;
        a0++;
        a1++;
        a2++;
    } while (a3 < 0xA);
    Work_free_ctr = 0x12C;
}

extern u8 Work_chain_ctr[];
extern u8 Work_chain_end[];
extern u8 Work_chain_top[];
void Work_chain_init(s32 arg0);
void Work_chain_init(s32 arg0) {
    void *var_s0;
    void **temp_s1;
    s32 temp_s2;
    s32 temp_s3;

    temp_s3 = arg0 & 0xFF;
    temp_s2 = temp_s3 * 4;
    temp_s1 = (void *) (Work_chain_top + temp_s2);
    var_s0 = *temp_s1;
    if (var_s0 != 0) {
        do {
            Push_work(var_s0);
            var_s0 = M2C_FIELD(var_s0, void **, 0xC);
        } while (var_s0 != 0);
    }
    *temp_s1 = 0;
    *(s32 *)(Work_chain_end + temp_s2) = 0;
    *(s16 *)(Work_chain_ctr + (temp_s3 * 2)) = 0;
}


extern u8 Work_chain_top[];

void Work_move(s32 arg0) {
    void *var_s0;

    var_s0 = (void *) ((((s32 *)Work_chain_top)[(arg0 & 0xFF)]));
    if (var_s0 != 0) {
        do {
            M2C_FIELD(var_s0, s32 (**)(void *), 0x10)(var_s0);
            var_s0 = M2C_FIELD(var_s0, void **, 0xC);
        } while (var_s0 != 0);
    }
}

extern void (*Pull_work_jmp__111[])();
void *Pull_work(s32 arg0, s32 arg1, s32 arg2);
void *Pull_work(s32 arg0, s32 arg1, s32 arg2) {
    s16 *temp_v1_2;
    s16 temp_v1;
    void *temp_s0;

    if (Work_free_ctr == 0) {
        return 0;
    }
    temp_s0 = Work_free_top;
    Work_free_top = M2C_FIELD(temp_s0, void **, 8);
    if (--Work_free_ctr == 0) {
        Work_free_end = 0;
    }
    temp_v1_2 = (void *) ((u8 *)Work_chain_ctr + ((arg1 & 0xFF) * 2));
    *temp_v1_2 += 1;
    memset((s32) temp_s0, 0, 0x140);
    M2C_FIELD(temp_s0, s8 *, 3) = (s8) arg1;
    Pull_work_jmp__111[(arg2 & 0xFF)](arg0, temp_s0, arg1);
    return temp_s0;
}

void Pull_work_top(void *arg0, void *arg1, s32 arg2);
void Pull_work_top(void *arg0, void *arg1, s32 arg2) {
    s32 temp_a0;
    void **temp_a0_2;
    void **temp_a2;

    temp_a0 = (arg2 & 0xFF) * 4;
    temp_a2 = (void *) ((u8 *)Work_chain_top + temp_a0);
    if (*temp_a2 == 0) {
        temp_a0_2 = (void **)((u8 *)Work_chain_end + temp_a0);
        if (*temp_a0_2 == 0) {
            *temp_a0_2 = arg1;
            *temp_a2 = arg1;
            return;
        }
    }
    M2C_FIELD(arg1, s32 *, 8) = 0;
    M2C_FIELD(arg1, void **, 0xC) = (void *) *temp_a2;
    M2C_FIELD(*temp_a2, void **, 8) = arg1;
    *temp_a2 = arg1;
}

void Pull_work_end(s32 unused, void *arg1, s32 arg2);
void Pull_work_end(s32 unused, void *arg1, s32 arg2) {
    s32 temp_a0;
    void **temp_a0_2;
    void **temp_a2;
    void **temp_a3;

    temp_a0 = (arg2 & 0xFF) * 4;
    temp_a3 = (void *) ((u8 *)Work_chain_top + temp_a0);
    if (*temp_a3 == 0) {
        temp_a2 = (void *) ((u8 *)Work_chain_end + temp_a0);
        if (*temp_a2 == 0) {
            *temp_a2 = arg1;
            *temp_a3 = arg1;
            return;
        }
    }
    temp_a0_2 = (void *) ((u8 *)Work_chain_end + temp_a0);
    M2C_FIELD(arg1, s32 *, 0xC) = 0;
    M2C_FIELD(arg1, void **, 8) = (void *) *temp_a0_2;
    M2C_FIELD(*temp_a0_2, void **, 0xC) = arg1;
    *temp_a0_2 = arg1;
}

typedef struct WorkNode {
    u8 pad0[8];
    struct WorkNode *next;
    struct WorkNode *prev;
} WorkNode;
void Pull_work_prev(void *arg0, void *arg1, s32 arg2);
void Pull_work_prev(void *arg0, void *arg1, s32 arg2) {
    WorkNode *a = (WorkNode *)arg0;
    WorkNode *b = (WorkNode *)arg1;
    WorkNode *temp_v1;

    temp_v1 = a->next;
    if (temp_v1 == 0) {
        b->next = 0;
        b->prev = a;
        a->next = b;
        *(void **)(Work_chain_top + ((u8)arg2) * 4) = b;
        return;
    }
    b->next = temp_v1;
    b->prev = a;
    a->next->prev = b;
    a->next = b;
}

typedef struct WN { u8 pad0[3]; u8 idx; s32 pad1; struct WN *prev; struct WN *next; } WN;
void Pull_work_next(WN *arg0, WN *arg1, s32 arg2);
void Pull_work_next(WN *arg0, WN *arg1, s32 arg2) {
    if (arg0->next == 0) {
        arg1->next = 0;
        arg1->prev = arg0;
        arg0->next = arg1;
        ((WN **)Work_chain_end)[arg2 & 0xFF] = arg1;
        return;
    }
    arg1->prev = arg0;
    arg1->next = arg0->next;
    arg0->next->prev = arg1;
    arg0->next = arg1;
}

extern s16 Work_free_ctr;
extern void *Work_free_end;
extern void *Work_free_top;
void Push_work(void *p) {
    WN *arg0 = (WN *)p;
    WN *n;
    WN *m;
    n = arg0->prev;
    if (n == 0) {
        m = arg0->next;
        ((WN **)Work_chain_top)[arg0->idx] = m;
        if (m == 0) {
            ((WN **)Work_chain_end)[arg0->idx] = 0;
        } else {
            m->prev = 0;
        }
    } else {
        m = arg0->next;
        if (m == 0) {
            ((WN **)Work_chain_end)[arg0->idx] = n;
            n->next = 0;
        } else {
            n->next = m;
            arg0->next->prev = arg0->prev;
        }
    }
    ((s16 *)Work_chain_ctr)[arg0->idx] -= 1;
    if (Work_free_end != 0) {
        ((WN *)Work_free_end)->prev = arg0;
    } else {
        Work_free_top = arg0;
    }
    arg0->prev = 0;
    Work_free_end = arg0;
    Work_free_ctr += 1;
}

extern s16 Hitck_chain_ctr;
extern s32 Hitck_chain_end;
extern s32 Hitck_chain_top;
extern s16 Hitck_free_ctr;
extern void *Hitck_free_end;
extern M2C_UNK *Hitck_free_top;
extern u8 Hitck_work[];
s32 Hitck_init(void);
s32 Hitck_init(void) {
    s32 var_s0;
    u8 *var_s1;
    s32 *var_v1;
    s32 *var_a0;
    s16 *var_a1;
    s32 temp_a0;
    s32 temp_v0;
    s32 var_a2;

    Hitck_free_top = (void *)Hitck_work;
    Hitck_free_end = Hitck_work + 0x2E80;
    var_s1 = (void *)Hitck_work;
    var_s0 = 0;
    do {
        temp_v0 = memset((s32) var_s1, 0, 0x180);
        temp_a0 = var_s0 + 1;
        if (temp_a0 != 0x20) {
            M2C_FIELD(var_s1, void **, 8) = (void *) (Hitck_work + (temp_a0 * 0x180));
        }
        var_s0 += 1;
        var_s1 += 0x180;
    } while (var_s0 < 0x20);
    var_v1 = &Hitck_chain_top;
    var_a0 = &Hitck_chain_end;
    var_a1 = &Hitck_chain_ctr;
    var_a2 = 0;
    do {
        *var_v1 = 0;
        *var_a0 = 0;
        *var_a1 = 0;
        var_a2 += 1;
        var_v1 += 1;
        var_a0 += 1;
        var_a1 += 1;
    } while (var_a2 <= 0);
    Hitck_free_ctr = 0x20;
    return temp_v0;
}

extern M2C_UNK Hitck_chain_top;
void Hitck_move(s32 arg0);
void Hitck_move(s32 arg0) {
    void *var_s0;

    var_s0 = (void *) (*(&Hitck_chain_top + (arg0 & 0x7F)));
    if (var_s0 != 0) {
        do {
            M2C_FIELD(var_s0, M2C_UNK (**)(void *), 0x10)(var_s0);
            var_s0 = M2C_FIELD(var_s0, void **, 0xC);
        } while (var_s0 != 0);
    }
}

extern void (*Pull_hitck_jmp__228[])();
void *Pull_hitck(s32 arg0, s32 arg1, s32 arg2);
void *Pull_hitck(s32 arg0, s32 arg1, s32 arg2) {
    void *temp_s0;
    s32 temp_s1;
    u8 b;

    if (Hitck_free_ctr == 0) {
        return 0;
    }
    temp_s0 = Hitck_free_top;
    Hitck_free_top = M2C_FIELD(temp_s0, void **, 8);
    if (--Hitck_free_ctr == 0) {
        Hitck_free_end = 0;
    }
    b = (u8) arg1;
    temp_s1 = b & 0x7F;
    (&Hitck_chain_ctr)[temp_s1] += 1;
    memset((s32) temp_s0, 0, 0x180);
    M2C_FIELD(temp_s0, s8 *, 3) = (s8) arg1;
    Pull_hitck_jmp__228[(arg2 & 0xFF)](arg0, temp_s0, temp_s1 & 0xFF);
    return temp_s0;
}

extern M2C_UNK Hitck_chain_end;
void Pull_hitck_top(void *arg0, void *arg1, s32 arg2);
void Pull_hitck_top(void *arg0, void *arg1, s32 arg2) {
    s32 temp_a0;
    void **temp_a0_2;
    void **temp_a2;

    temp_a0 = (arg2 & 0xFF) * 4;
    temp_a2 = (void **) ((u8 *) &Hitck_chain_top + temp_a0);
    if (*temp_a2 == 0) {
        temp_a0_2 = (void **) ((u8 *) &Hitck_chain_end + temp_a0);
        if (*temp_a0_2 == 0) {
            *temp_a0_2 = arg1;
            *temp_a2 = arg1;
            return;
        }
    }
    M2C_FIELD(arg1, s32 *, 8) = 0;
    M2C_FIELD(arg1, void **, 0xC) = (void *) *temp_a2;
    M2C_FIELD(*temp_a2, void **, 8) = arg1;
    *temp_a2 = arg1;
}

extern M2C_UNK Hitck_chain_end;
void Pull_hitck_end(void *arg0, void *arg1, s32 arg2);
void Pull_hitck_end(void *arg0, void *arg1, s32 arg2) {
    s32 temp_a0;
    void **temp_a0_2;
    void **temp_a2;
    void **temp_a3;

    temp_a0 = (arg2 & 0xFF) * 4;
    temp_a3 = (void **) ((char *) &Hitck_chain_top + temp_a0);
    if (*temp_a3 == 0) {
        temp_a2 = (void **) ((char *) &Hitck_chain_end + temp_a0);
        if (*temp_a2 == 0) {
            *temp_a2 = arg1;
            *temp_a3 = arg1;
            return;
        }
        goto block_4;
    }
block_4:
    temp_a0_2 = (void **) ((char *) &Hitck_chain_end + temp_a0);
    M2C_FIELD(arg1, s32 *, 0xC) = 0;
    M2C_FIELD(arg1, void **, 8) = (void *) *temp_a0_2;
    M2C_FIELD(*temp_a0_2, void **, 0xC) = arg1;
    *temp_a0_2 = arg1;
}

void Pull_hitck_prev(void *arg0, void *arg1, s32 arg2);
void Pull_hitck_prev(void *arg0, void *arg1, s32 arg2) {
    typedef struct LocalNode { u8 pad[8]; struct LocalNode *next, *prev; } LocalNode;
    LocalNode *a = (LocalNode *)arg0;
    LocalNode *b = (LocalNode *)arg1;
    LocalNode *temp_v1;

    temp_v1 = a->next;
    if (temp_v1 == 0) {
        b->next = 0;
        b->prev = a;
        a->next = b;
        *(void **)((u8 *)&Hitck_chain_top + ((u8)arg2) * 4) = b;
        return;
    }
    b->next = temp_v1;
    b->prev = a;
    a->next->prev = b;
    a->next = b;
}

void Pull_hitck_next(void *arg0, void *arg1, s32 arg2);
void Pull_hitck_next(void *arg0, void *arg1, s32 arg2) {
    void **a = (void **)arg0;
    void **b = (void **)arg1;

    if (a[3] == 0) {
        b[3] = 0;
        b[2] = a;
        a[3] = b;
        ((void **)&Hitck_chain_end)[arg2 & 0xFF] = b;
        return;
    }
    b[2] = a;
    b[3] = a[3];
    ((void **)a[3])[2] = b;
    a[3] = b;
}

void Push_hitck(void *p);
void Push_hitck(void *p) {
    WN *arg0 = (WN *)p;
    WN *n;
    WN *m;
    n = arg0->prev;
    if (n == 0) {
        m = arg0->next;
        ((WN **)&Hitck_chain_top)[arg0->idx & 0x7F] = m;
        if (m == 0) {
            ((WN **)&Hitck_chain_end)[arg0->idx & 0x7F] = 0;
        } else {
            m->prev = 0;
        }
    } else {
        m = arg0->next;
        if (m == 0) {
            ((WN **)&Hitck_chain_end)[arg0->idx & 0x7F] = n;
            n->next = 0;
        } else {
            n->next = m;
            arg0->next->prev = arg0->prev;
        }
    }
    (&Hitck_chain_ctr)[arg0->idx & 0x7F] -= 1;
    if (Hitck_free_end != 0) {
        ((WN *)Hitck_free_end)->prev = arg0;
    } else {
        Hitck_free_top = (void *)arg0;
    }
    arg0->prev = 0;
    Hitck_free_end = arg0;
    Hitck_free_ctr += 1;
}

extern s8 Trans_stk_ctr;
extern void *Trans_stk_ptr[][0x80];
static void push_stack(void *arg0);
static void push_stack(void *arg0) {
    s8 k = M2C_FIELD(arg0, s8 *, 0x24);
    s8 *ctr = (s8 *)&Trans_stk_ctr + k;
    if (*ctr < 0x80) {
        Trans_stk_ptr[k][(*ctr)++] = arg0;
    }
}

extern s8 Trans_stk_ctr;
void WorkStackClear(void) {
    s32 i;
    u8 *p;
    p = (u8 *)&Trans_stk_ctr;
    i = 0;
    do {
        i += 2;
        p[0] = 0;
        p[1] = 0;
        p += 2;
    } while (i < 8);
}

void WorkStackSort(void);
void WorkStackSort(void) {
    s32 i;
    s32 j;
    s32 k;
    void *a;
    void *b;
    void **q;
    void **p;
    s8 *ctr;
    void **base;
    s8 n;

    ctr = (s8 *)&Trans_stk_ctr;
    base = Trans_stk_ptr[0];
    i = 0;
    do {
        if (*ctr >= 2) {
            j = 0;
            p = base;
            while (n = *ctr, j < n - 1) {
                k = j + 1;
                q = &base[k];
                while (k < n) {
                    a = *p;
                    b = *q;
                    if (((s8 *)a)[0x8B] < ((s8 *)b)[0x8B]) {
                        *p = b;
                        *q = a;
                    }
                    q++;
                    k++;
                }
                p++;
                j++;
            }
        }
        i++;
        ctr++;
        base += 0x80;
    } while (i < 8);
}

void Player_trans(void);
void Player_trans(void) {
    PLW *var_a0;
    s32 var_t0;
    var_a0 = player_work;
    for (var_t0 = 0; var_t0 < 2; var_t0++, var_a0++) {
        if (var_a0->unk_002 != 0) {
            push_stack(var_a0);
        }
    }
}

void Work_trans(s32 arg0);
void Work_trans(s32 arg0) {
    void *p;
    p = (void *)(((s32 *)Work_chain_top)[(arg0 & 0xFF)]);
    if (p != 0) {
        do {
            if (M2C_FIELD(p, s8 *, 2) != 0) {
                push_stack(p);
            }
            p = M2C_FIELD(p, void **, 0xC);
        } while (p != 0);
    }
}

void Hitck_trans(s32 arg0);
void Hitck_trans(s32 arg0) {
    void *p;
    p = (void *)(&Hitck_chain_top)[arg0 & 0x7F];
    if (p != 0) {
        do {
            if (M2C_FIELD(p, s8 *, 2) != 0) {
                push_stack(p);
            }
            p = M2C_FIELD(p, void **, 0xC);
        } while (p != 0);
    }
}
