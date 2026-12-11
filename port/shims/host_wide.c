/* P145: the 16:9 picture of the desktop game and the PSP (docs/native-port.md "Widescreen"). The frame is 854 columns instead of 640 and
 * the game goes on drawing in its own coordinates, 0..640 in the middle: what its projections put left and right of the 4:3
 * picture now shows. Only drawing is touched here; functions of this file win over the matched ones, which stay linked as
 * <name>__matched. What the game laid out for 640 columns:
 *   fight HUD (gauge grid)   each half moves to its frame edge, the timer stays in the middle
 *   full-screen fades        widened (port_wide_full)
 *   menu backdrop, wipe      enlarged to cover the frame (undistorted; the backdrop keeps its flames at the bottom)
 *   menu bars at the edge    their outer ends move out to the frame edge
 *   stages                   where the art ends inside the frame, the same art stretched to the frame's width lies behind (under) */
#if defined(__wasm__) || defined(__PSP__)
#include <string.h>
#include "port_gfx.h"
#include "port_hal.h"

#ifdef __PSP__
#include "psp_gu_2d.h"
#include "psp_gu_mesh.h"
#define port_wide psp_wide                                 /* the header's is 0 here */
#else
__attribute__((import_module("env"), import_name("port_hal_host_video"))) int port_hal_host_video(int op, int value);
void port_gpu_submit(PortHalPrim prim, const PortHalState *st, const PortHalVertex *v, uint32_t n);
#endif

#define MARGIN 107                                         /* wasm_host_hal.c VID_WIDE_W */
#define ZOOM ((640 + 2 * MARGIN) / 640.0f)
int port_wide, port_wide_probe;
static int lo, hi;                                         /* columns open left of 0 and right of 640 */
static int narrow;                                         /* a 4:3 scene: nothing beyond its edges */
static int easy_select;                                    /* frames since that screen ran */
static void view(void);                                    /* after a change of lo, hi, how, move_x, mirror (PSP) */
void port_wide_begin_frame(void) {
#ifdef __PSP__
    port_wide = psp_gu_2d_get_screen_mode() == PSP_GU_2D_SCREEN_WIDE ? MARGIN : 0;
#else
    port_wide = port_hal_host_video(3, 0) & 0x40 ? MARGIN : 0;
#endif
    lo = hi = narrow ? 0 : port_wide;
    view();
    if (easy_select) easy_select--;
}

/* How the draws are placed in the wide frame. Some wait for the end of their work: its side depends on all of it. */
static enum { PLAIN, BACKDROP, WIPE, EDGES, UNDER, MIRROR, HUD, SIDES, SLANT, SLANT2 } how;   /* from HUD on: held */
static float move_x;
/* HUD: what lies inside the timer's diamond stays there; the top bars (ids 0 to 0x11 of the gauge set: life, its red, frame and
   grey, the green bar under it) are stretched about their inner end, so their ends still run into the diamond. */
#define BAR_IN 280                                         /* a left bar's inner end; the right's is 640 - BAR_IN */
#define BAR_K ((BAR_IN - 22 + MARGIN) / (float)(BAR_IN - 22))   /* its outer end (22) moves out by MARGIN */
static float stretch_a;                                    /* the axis, 0: none */
static float hud_move(float x0, float x1) { return x0 >= 256 && x1 <= 384 ? 0 : x0 + x1 < 600 ? -MARGIN : x0 + x1 > 680 ? MARGIN : 0; }
static int hud_bar;                                        /* the work drawn is a top bar */
static int mirror;                                         /* MIRROR: the axis, from x 640 */
#ifndef __PSP__
static void view(void) {}
static void hud_end(void) {}
typedef struct { PortHalPrim prim; PortHalState st; PortHalVertex v[3]; int n; } Held;
static Held held[1024];
static int nheld;

static void clipped(PortHalPrim prim, PortHalState *st, PortHalVertex *v, int n, int sx0, int sx1) {
    st->sx0 = (int16_t)sx0;
    st->sx1 = (int16_t)sx1;
    port_gpu_submit(prim, st, v, (uint32_t)n);
}
static void place(PortHalPrim prim, PortHalState *st, PortHalVertex *v, int n) {
    int i;
    for (i = 0; i < n; i++) {
        float x = v[i].x;
        if (how == BACKDROP) { x = 320 + (x - 320) * ZOOM; v[i].y = 448 + (v[i].y - 448) * ZOOM; }
        else if (how == WIPE) { x = 320 + (x - 320) * ZOOM; v[i].y = 224 + (v[i].y - 224) * ZOOM; }
        else if (how == UNDER) x = 320 + (x - 320) * ZOOM;
        else if (how == MIRROR) x = 2 * (640.0f + mirror) - x;
        else if (how == EDGES) x += x < 4 ? -MARGIN - 4 : x > 636 ? MARGIN + 4 : 0;
        else if (stretch_a) x = stretch_a + (x - stretch_a) * BAR_K;
        v[i].x = x + move_x + (float)port_wide;
    }
    if (how == UNDER) {                                    /* the 4:3 part is covered anyway: the two side strips only */
        float x0 = v[0].x, x1 = v[0].x;
        for (i = 1; i < n; i++) { if (v[i].x < x0) x0 = v[i].x; if (v[i].x > x1) x1 = v[i].x; }
        if (x0 < (float)port_wide) clipped(prim, st, v, n, 0, port_wide - 1);
        if (x1 >= (float)(port_wide + flWidth)) clipped(prim, st, v, n, port_wide + flWidth, 2 * port_wide + flWidth - 1);
    } else clipped(prim, st, v, n, port_wide - lo, port_wide + flWidth + hi - 1);
}
void port_wide_submit(PortHalPrim prim, PortHalState *st, PortHalVertex *v, int n) {
    Held *h = &held[nheld];
    if (!port_wide) { port_gpu_submit(prim, st, v, (uint32_t)n); return; }
    if (how < HUD || nheld == (int)(sizeof held / sizeof *held)) { place(prim, st, v, n); return; }
    h->prim = prim; h->st = *st; h->n = n;
    memcpy(h->v, v, (size_t)n * sizeof *v);
    nheld++;
}
#else
/* PSP: the GE transforms the models, so a placement is a change of the screen mapping (psp_gu_2d_set_view); panels whose
   ends move by themselves go through the CPU (psp_gu_mesh_warp). */
extern signed char stage_type;
static void view(void) {
    PspGu2dView v = { 1, move_x, 1, 0, (float)-lo, (float)(640 + hi) };
    if (!port_wide) return;
    if (how == BACKDROP || how == WIPE) { v.ax = ZOOM; v.bx = 320 - 320 * ZOOM; }
    if (stretch_a) { v.ax = BAR_K; v.bx = stretch_a - stretch_a * BAR_K; }
    if (how == BACKDROP) { v.ay = ZOOM; v.by = 448 - 448 * ZOOM; }
    if (how == WIPE) { v.ay = ZOOM; v.by = 224 - 224 * ZOOM; }
    psp_gu_2d_set_view(&v);
}
static int sides_due, sides_due_mirror;                                      /* stage_under's fill, when the stage is drawn */
void psp_gpu_bridge_copy_columns(float d0, float d1, float s0, float s1, int gaps);
void port_wide_sides(void) {                               /* before each Z-only flClear: the one after the stage */
    const float k = 480 / 854.0f, m = MARGIN * k;          /* to PSP pixels */
    if (!sides_due) return;
    sides_due = 0;
    if (sides_due_mirror < MARGIN) {
        const float x = (640 + MARGIN + (float)sides_due_mirror) * k;
        psp_gpu_bridge_copy_columns(x, 480, x, 2 * x - 480, 0);
    }
    psp_gpu_bridge_copy_columns(0, m, 240 - 240 / ZOOM, 240 - (240 - m) / ZOOM, 1);
    psp_gpu_bridge_copy_columns(480 - m, 480, 240 + (240 - m) / ZOOM, 240 + 240 / ZOOM, 1);
}
/* The stage's soft edges blend into the clear colour: the sky's where they show (read off the picture). */
unsigned port_wide_clear(unsigned argb) {
    if (!sides_due) return argb;
    return stage_type == 2 ? 0xFF3C78D2 : stage_type == 5 ? 0xFF5AA0EB : argb;
}
static float span0, span1;                                 /* SLANT: the work's columns */
static void warp(float *x, float *y) {
    if (how == EDGES) { *x += *x < 4 ? -MARGIN - 4 : *x > 636 ? MARGIN + 4 : 0; return; }
    if (span0 + span1 < 640 ? *x > span0 + 6 : *x < span1 - 6) return;
    *x += span0 + span1 < 640 ? -MARGIN : MARGIN;
    *y += how == SLANT2 && span0 + span1 >= 640 ? -MARGIN : MARGIN;
}
static void span(void *wk, int kind, void (*draw)(void *, int), int mode) {
    psp_gu_2d_span[0] = 1e9f;
    psp_gu_2d_span[1] = -1e9f;
    psp_gu_2d_measure = mode;
    draw(wk, kind);
    psp_gu_2d_measure = 0;
}
/* A HUD work's shift stays until something else is drawn: most of them follow each other. */
static int hud_view;
static void hud_end(void) {
    if (!hud_view) return;
    hud_view = 0;
    move_x = stretch_a = 0;
    view();
}
static float hud_side(void) {
    return hud_move(psp_gu_2d_span[0], psp_gu_2d_span[1]);
}
#endif
/* flps0D00: a rectangle over the whole 4:3 picture covers the whole frame */
void port_wide_full(float *x0, float *x1) {
    if (port_wide && *x0 <= 0 && *x1 >= (float)flWidth) { if (!port_wide_probe) lo = hi = port_wide; *x0 -= (float)port_wide; *x1 += (float)port_wide; view(); }
}

/* ---- which grid (camera) the game draws on ---- */
static enum { G_OTHER, G_STAGE, G_GAUGE } grid;
static int in_fight;
static void stage_under(void);
static void grid_set(int g) {
    grid = g;
    lo = hi = narrow ? 0 : port_wide;                      /* ends stage_under's cut */
    hud_end();
    if (port_wide_probe) { lo = -320; hi = -319; }         /* nothing but the stage */
    view();
}
void camera_set_on_stage_grid__matched(int cam);
void camera_set_on_stage_grid(int cam) {
    if (port_wide_probe) { lo = hi = port_wide; flClear(1, (unsigned)port_wide_probe); }
    if (narrow) lo = hi = 0;
    view();
    camera_set_on_stage_grid__matched(cam);
    grid = G_STAGE;
    if (in_fight && port_wide) stage_under();
}
#define GRID(name, sig, arg, g) \
    void camera_set_on_##name##_grid__matched sig; \
    void camera_set_on_##name##_grid sig { camera_set_on_##name##_grid__matched arg; grid_set(g); }
GRID(player, (int cam), (cam), G_OTHER)
GRID(demo, (int cam), (cam), G_OTHER)
GRID(ad_demo, (int cam), (cam), G_OTHER)
GRID(cockpit, (void), (), G_OTHER)
GRID(cockpit2, (void), (), G_OTHER)
GRID(gauge, (void), (), G_GAUGE)
/* Arcade story scenes drawn for 640 columns stay 4:3: dm20 (a stage behind panels) and dm21 to dm25. */
static int story;                                          /* Dm21_set to Dm25_set ran for this draw */
static void scene(void (*draw)(void), int is43) {
    if (is43) narrow = 1;
#ifdef __PSP__
    if (is43) { lo = hi = 0; view(); }
#endif
    draw();
    narrow = story = 0;
    lo = hi = port_wide;
    view();
}
#define STORY(n) int Dm##n##_set__matched(void); int Dm##n##_set(void) { story = 1; return Dm##n##_set__matched(); }
STORY(21) STORY(22) STORY(23) STORY(24) STORY(25)
void draw_dm20__matched(void);
void draw_dm20(void) { scene(draw_dm20__matched, 1); }
void draw_dm23__matched(void);
void draw_dm23(void) { scene(draw_dm23__matched, story); } /* most menus and scenes */
void draw_game__matched(void);
void draw_game(void) {
    in_fight = 1;
    draw_game__matched();
    hud_end();
    in_fight = 0;
    grid = G_OTHER;
}

/* ---- works (draw_work_model_sub, through host_options.c) ---- */
extern unsigned char model_work[];
void cs_menu_000__matched(void *wk);
static void *menu_move;                                    /* cs_menu_move, the mode select's move function */
void cs_menu_000(void *wk) { menu_move = *(void **)((unsigned char *)wk + 0x10); cs_menu_000__matched(wk); }
void sel_item01(void *wk);                                 /* arcade groove select: the two big panels */
void sel_item10(void *wk);                                 /* arcade character select */
int EasySelectMainMove__matched(void);                     /* the select of every mode but arcade (src/esel.c) */
int EasySelectMainMove(void) { easy_select = 2; return EasySelectMainMove__matched(); }

static int in_under = PLAIN, skip_back = -1;               /* -1: none */

static int hud_centre(int set, int id) {                   /* the timer and what stands on its plate */
    return set != 0x40 || id == 8 || id == 9 || id == 0x13 || id == 0x14 || (id >= 0x28 && id <= 0x31) || id == 0xC4;
}
static int work_how(const unsigned char *w, int kind, int set, int id) {
    void *move = *(void *const *)(w + 0x10);
    if (grid == G_GAUGE) return hud_centre(set, id) ? PLAIN : HUD;
    if (grid == G_STAGE) return in_under;
    if (kind == 9) return WIPE;
    if (set == 0x60 && id <= 6) return BACKDROP;           /* orange wall and its flames: sel_item00, op_model_001 */
    if (set == 0x40 && move == menu_move && ((w[0x23] == 0 && id == 0) || w[0x23] == 5)) return EDGES;   /* title line, red bars */
    if (set == 0x40 && move == (void *)sel_item10 && (id == 0x20 || id == 0x23)) return SLANT2;   /* red and blue panels */
    if (set == 0x40 && move == (void *)sel_item01 && (w[0x20] < 2 || w[0x20] == 3)) return SIDES;
    if (set == 0x40 && easy_select && ((w[0x20] == 2 && id >= 1 && id <= 4) || (w[0x20] == 0xC && id == 6))) return EDGES;
    if (set == 0x40 && easy_select && ((w[0x20] == 0xB && id == 0xA) || (w[0x20] == 0 && (id == 0xB || id == 0xC)))) return SLANT;
    return PLAIN;
}
void port_wide_work(void *wk, int kind, void (*draw)(void *, int)) {
    const unsigned char *w = wk;
    const int set = (int)(*(unsigned char *const *)(w + 0x2C) - model_work), id = *(const short *)(w + 0x88);
#ifndef __PSP__
    float x0 = 1e9f, x1 = -1e9f;
    int i, k;
#endif
    if (!port_wide) { draw(wk, kind); return; }
    if (grid == G_STAGE && in_fight && id == skip_back) return;   /* stage_under drew it */
    how = work_how(w, kind & 0xFF, set, id);
    hud_bar = how == HUD && set == 0x40 && id <= 0x11;
#ifdef __PSP__
    if (how != HUD) hud_end();
    if (how == PLAIN) { draw(wk, kind); return; }
    if (how == HUD) {                                      /* its side: measured first, then every 8th time */
        static struct { const void *wk; int id, n; float side; } seen[64];
        const unsigned k = (unsigned)((uintptr_t)wk >> 4) * 2654435761u >> 26;
        if (seen[k].wk != wk || seen[k].id != id) {
            span(wk, kind, draw, 2);
            seen[k].wk = wk;
            seen[k].id = id;
            seen[k].n = (int)k;
            seen[k].side = hud_side();
        }
        how = PLAIN;
        {
            const float m = hud_bar ? 0 : seen[k].side, a = hud_bar && seen[k].side ? (seen[k].side < 0 ? BAR_IN : 640 - BAR_IN) : 0;
            if (!hud_view || move_x != m || stretch_a != a) { move_x = m; stretch_a = a; view(); }
        }
        hud_view = 1;
        if (++seen[k].n & 7) draw(wk, kind);
        else { span(wk, kind, draw, 1); seen[k].side = hud_side(); }
        return;
    } else {
        if (how == SIDES || how == SLANT || how == SLANT2) {
            span(wk, kind, draw, 2);
            span0 = psp_gu_2d_span[0];
            span1 = psp_gu_2d_span[1];
        }
        if (how == SIDES) move_x = span0 + span1 < 640 ? -79 : 79;
        if (how == EDGES || how == SLANT || how == SLANT2) psp_gu_mesh_warp = warp;
        view();
        draw(wk, kind);
        psp_gu_mesh_warp = 0;
    }
#else
    draw(wk, kind);
    for (i = 0; i < nheld; i++)
        for (k = 0; k < held[i].n; k++) {
            if (held[i].v[k].x < x0) x0 = held[i].v[k].x;
            if (held[i].v[k].x > x1) x1 = held[i].v[k].x;
        }
    if (how == HUD) move_x = hud_move(x0, x1);
    if (how == HUD && hud_bar && move_x) { stretch_a = move_x < 0 ? BAR_IN : 640 - BAR_IN; move_x = 0; }
    if (how == SIDES) move_x = x0 + x1 < 640 ? -79 : 79;   /* they end 28 columns outside the 4:3 picture */
    if (how == SLANT || how == SLANT2) {                   /* panels with 45 degree sides that fall outwards (SLANT2: the right one's rise) */
        const int left = x0 + x1 < 640;
        for (i = 0; i < nheld; i++)
            for (k = 0; k < held[i].n; k++) {
                PortHalVertex *v = &held[i].v[k];
                if (left ? v->x > x0 + 6 : v->x < x1 - 6) continue;   /* only the outer side moves out */
                v->x += left ? -MARGIN : MARGIN;
                v->y += how == SLANT2 && !left ? -MARGIN : MARGIN;
            }
    }
    for (i = 0; i < nheld; i++) place(held[i].prim, &held[i].st, held[i].v, held[i].n);
    nheld = 0;
    stretch_a = 0;
#endif
    move_x = 0;
    how = PLAIN;
    view();
}

/* ---- stage art that ends inside the wide frame ----
 * The 4:3 picture is always covered, so the same models stretched by 854/640 always cover the wide one. They are drawn first
 * and the Z buffer is cleared: only where the stage itself draws nothing do they show. Work ids (+0x88) by stage_type. */
static const struct { short back, n, id[3]; } under[11] = {   /* n -1: all works */
    [2] = { -1, 1, { 0 } },                                /* sky and dunes */
    [3] = { 1, 2, { 9, 0 } },                              /* clouds, land; behind them a white card (1) as wide as the frame */
    [4] = { -1, 2, { 0, 2 } },
    [5] = { -1, -1 },
    [6] = { -1, 3, { 0xB, 0, 0xC } },                      /* sky, roofs */
    [7] = { -1, 1, { 4 } },                                /* sky */
    [8] = { -1, 3, { 0xC, 0x27, 0x29 } },                  /* sky, town, roof */
    [9] = { -1, -1 },
};
extern signed char stage_type;
extern unsigned char scroll_work[];
static int work_id(const unsigned char *w) {               /* a model work of the stage chain, as draw_work_model(7) picks them */
    return w[2] && !(*(const int *)(w + 0x28) & 0x58000) && *(void *const *)(w + 0x2C) ? *(const short *)(w + 0x88) : -1;
}
extern unsigned char *Work_chain_top[];
void draw_work_model_sub(void *wk, int kind);
static void stage_under(void) {
    const int st = stage_type;
    unsigned char *w;
    int i;
    skip_back = -1;
#ifdef __PSP__
    sides_due = 0;
#endif
    if (st < 0 || st >= 11 || !under[st].n) return;
    if (under[st].back >= 0)
        for (w = Work_chain_top[7]; w; w = *(unsigned char **)(w + 0xC))
            if (work_id(w) == under[st].back) draw_work_model_sub(w, 7);
#ifdef __PSP__
    /* a second drawing is too slow here: port_wide_sides stretches the finished stage's picture into its gaps instead */
    skip_back = under[st].back;
    if (skip_back >= 0) flClear(0, 0);
    sides_due = 1;
    sides_due_mirror = st == 2 ? 49 + (192 - *(const short *)(scroll_work + 6) - *(const short *)(scroll_work + 0x52)) * 15 / 16 : MARGIN;
    (void)i;
    return;
#endif
    in_under = UNDER;
    for (i = 0; i < (under[st].n < 0 ? 1 : under[st].n); i++)
        for (w = Work_chain_top[7]; w; w = *(unsigned char **)(w + 0xC))
            if (under[st].n < 0 ? work_id(w) >= 0 : work_id(w) == under[st].id[i]) draw_work_model_sub(w, 7);
    in_under = PLAIN;
    skip_back = under[st].back;
    flClear(0, 0);
    /* The dunes end in torn mesh, from column 796 of 854 at the right end of the scroll (15 columns for 16 of scroll): from
       there on their mirror image, which joins without a seam. */
    mirror = 49 + (192 - *(const short *)(scroll_work + 6) - *(const short *)(scroll_work + 0x52)) * 15 / 16;
    if (st == 2 && mirror < port_wide) {
        lo = -640 - mirror;
        in_under = MIRROR;
        view();
        for (w = Work_chain_top[7]; w; w = *(unsigned char **)(w + 0xC))
            if (work_id(w) == 0) draw_work_model_sub(w, 7);
        in_under = PLAIN;
        lo = port_wide;
        hi = mirror;
        view();
        flClear(0, 0);
    }
}
/* the fighters' names (draw_playe_name) and nothing else is text on the gauge grid: SerifuDraw comes next */
void FontPut__matched(float z, void *node);
void FontPut(float z, void *node) {
    hud_end();
    if (port_wide && grid == G_GAUGE) move_x = *(short *)node < 320 ? -MARGIN : MARGIN;
    view();
    FontPut__matched(z, node);
    move_x = 0;
    view();
}
void SerifuDraw__matched(void);
void SerifuDraw(void) {
    hud_end();
    grid = G_OTHER;
    SerifuDraw__matched();
}
#endif
