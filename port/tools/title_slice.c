/* Host execution of the matched title state machine from a title entry state. */
#include <errno.h>
#include <inttypes.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "common.h"
#include "plw.h"
#include "m2c.h"
#include "port_asset.h"
#include "port_gfx.h"
#include "port_host.h"
#include "port_pad.h"
#ifdef PORT_TITLE_AUDIO
#include "port_snd.h"
#endif
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../third_party/stb_image_write.h"

SYS SystemWork;
SYS *Sys = &SystemWork;
u16 Psw[16];
s32 CS_ResetStop;
static uint64_t hash_state(uint64_t h, const void *data, size_t n);
static void unexpected_boundary(const char *name);

void MainDemo(void), demo_wait(void), demo_wait00(void), demo_wait01(void), demo_wait02(void);
void MainMenu(void), cs_main_menu00(void), cs_main_menu01(void), cs_main_menu02(void), cs_main_menu03(void);
void draw_dm23(void);
static void unexpected_state(void) { fputs("title_slice: unexpected demo state\n", stderr); exit(2); }
void (*main_demo_jmp__38[])() = {
    unexpected_state, unexpected_state, unexpected_state, unexpected_state,
    unexpected_state, demo_wait, unexpected_state, unexpected_state,
    unexpected_state, unexpected_state, unexpected_state, unexpected_state
};
void (*demo_wait_jmp__145[])() = {demo_wait00, demo_wait01, demo_wait02};
void (*cs_main_menu_jmp__66[])() = {
    cs_main_menu00, cs_main_menu01, cs_main_menu02, cs_main_menu03,
    unexpected_state, unexpected_state, unexpected_state, unexpected_state,
    unexpected_state, unexpected_state
};

static unsigned logo_init, camera_moves, work_moves, draws, copyright_calls;
static unsigned fade_calls, sound_calls, overlay_calls, random_calls;
static unsigned init_steps, bound_materials;
static unsigned title_handles[12];
static unsigned title_font_handle;
static unsigned char *title_color_bytes;
static const unsigned char *title_vertex_colors[46];
static PortPmd title_model;
static uint64_t resource_hash;
/* Host counterparts of the guest state written at 0x3583D8..0x358614. */
static s32 screen_work[8], bg_type, bg_color;
static unsigned char color_ram[16][0x30];
static unsigned char work_chain_count[10], trans_stack_count[8];
static unsigned char hitck_state[0x20], player_state[2][0x4cc];
static struct { unsigned char id, opponent, disp_prio, unused; uint32_t table_offset; } title_players[2];
static unsigned work_free_count, hitck_free_count;
static struct { unsigned char data[8]; unsigned char group, slot, active; unsigned char work[0x140]; } title_objects[8];
static struct { int time; float value[3]; } title_color_keys[8];
static struct { int time; float value; } title_alpha_keys[8];
static float title_positions[8][3];
static unsigned title_sound_requests, frame_camera_calls, frame_work_calls[2], frame_object_calls[8];
static unsigned draw_init_calls, model_draw_calls, rendered_frames;
static unsigned projected_triangles;
static unsigned onscreen_triangles;
static int draw_camera_grid;
static void (*scheduled_draw)(void);
static uint64_t frame_hashes[60];
static uint64_t menu_frame_hashes[51];
static struct { signed char enabled, index; s32 intensity, color; float density; } title_fog;
static float cam_w[0x100 / 4];
static unsigned char font_on;
static int insert_timer, insert_flag, queued_text_count;
static struct { short x, y; char text[56]; } queued_text[4];
/* Guest menu tables are copied from the ELF, never substituted with host order. */
s8 result_flag, cursor, CS_Option_Work[0x80], mode_nml_tbl[7], mode_sec_tbl[8];
s8 modemax, *modetbl, CS_PadInfo[0x10], enable_mode_tbl[2];
s8 menu_up_tbl[9], menu_down_tbl[9], menu_left_tbl[9], menu_right_tbl[9];
s8 *mode_udlr_tbl[4] = {menu_up_tbl, menu_down_tbl, menu_left_tbl, menu_right_tbl};
s16 lever;
struct { float a, b, c, d; } op_argb_tbl[14];
struct { float x, y, z; } op_p3_tbl[4], cs_menu_001_pos[9], cs_menu_pos[3];
struct { s8 state, model, kind; u8 id; s8 pos; } menu_model_set00_tbl[3];
u8 model_work[0x140];
struct { float x, y, z; } cs_submenu_pos2[2], cs_submenu_pos3[3];
s8 set01_arc_id[3];
static char menu_text[3][2][80];
static char *menu_text_rows[3][2];
char **menu_mes_tbl[16];
static u8 menu_works[24][0x140];
static unsigned menu_work_count, menu_init_mask, menu_load_count, menu_sound_calls;
static unsigned menu_work_moves, menu_draw_calls;
static unsigned menu_model_boundaries;
#ifdef PORT_TITLE_AUDIO
static uint64_t audio_hash;
static long audio_sample_frames;
static size_t audio_nonzero, title_nonzero, pre_bgm_nonzero;
static int audio_frame_index, bgm_start_frame, bgm_start_count, first_menu_se_frame, menu_se_requests, se_count_base;
static FILE *audio_capture;
void sdInitN(void);
int sdStreamStartN(int);
void sdRequestN(int, unsigned, int, int);
static void title_audio_import_options(void) {
    const char *path = getenv("PORT_TITLE_OPTION_RAM");
    FILE *f;
    if (!path || !*path) unexpected_boundary("PORT_TITLE_OPTION_RAM is required for audio");
    f = fopen(path, "rb");
    if (!f || fseek(f, 0, SEEK_END) || ftell(f) != 0x2000000L ||
        fseek(f, 0x517B50L, SEEK_SET) ||
        fread(CS_Option_Work, 1, sizeof CS_Option_Work, f) != sizeof CS_Option_Work ||
        fclose(f))
        unexpected_boundary("title option RAM capture");
    if (CS_Option_Work[0xB] != 1 || CS_Option_Work[0xC] != 1)
        unexpected_boundary("captured title sound options");
}
static void title_audio_request(int code, unsigned id, int pan, int prio) {
    (void)pan; (void)prio;
    if (Sys->unk_000[0] == 3 && code == 0x11 && id >= 0x90 && id <= 0x94) {
        if (first_menu_se_frame < 0) first_menu_se_frame = audio_frame_index;
        menu_se_requests++;
    }
}
static void title_audio_frame(void) {
    int16_t pcm[2 * (PORT_SND_RATE / 60)];
    size_t i;
    port_snd_render(pcm, PORT_SND_RATE / 60);
    if (audio_capture && fwrite(pcm, sizeof pcm, 1, audio_capture) != 1)
        unexpected_boundary("audio PCM capture write");
    audio_hash = hash_state(audio_hash, pcm, sizeof pcm);
    audio_sample_frames += PORT_SND_RATE / 60;
    for (i = 0; i < sizeof pcm / sizeof pcm[0]; i++) audio_nonzero += pcm[i] != 0;
    audio_frame_index++;
}
#else
static void title_audio_frame(void) { }
#endif
static int draw_menu_callback;
static void unexpected_boundary(const char *name) {
    fprintf(stderr, "title_slice: unexpected boundary %s\n", name);
    exit(2);
}
void (*cs_menu_move_jp__432[])() = {unexpected_state};
extern unsigned char flPs2State[0x420];
int port_gpu_active(void);

/* Only the calls reached by the documented idle title entry are admitted. */
s32 CS_SoftResetCheck(M2C_UNK arg) {
    if (arg != 0 && !(arg == 1 && Sys->unk_000[0] == 3))
        unexpected_boundary("CS_SoftResetCheck argument");
    return 0;
}
s32 Rnd(void) { random_calls++; return 0; }
void LoadReqKill(void) { if (logo_init && !menu_init_mask) unexpected_boundary("LoadReqKill again"); }
#ifndef PORT_TITLE_AUDIO
void sdStreamStopN(void) { sound_calls++; }
s32 sdAllSeOffN(void) { sound_calls++; return 0; }
s32 sdOpenVoiceLoadN(void) { sound_calls++; return 0; }
#endif
static uint64_t hash_state(uint64_t h, const void *data, size_t n);
static void init_step(const char *name, unsigned bit) {
    if (init_steps & bit) unexpected_boundary(name);
    init_steps |= bit;
    printf("title_slice: initializer call %s\n", name);
}
static void elf_bytes(uint32_t addr, void *out, long size, const char *name) {
    const char *path = getenv("PORT_ELF");
    unsigned char eh[0x34], ph[0x20];
    FILE *f;
    int i, count, stride;
    uint32_t table;
    if (!path) path = "../disc/SLUS_202.46";
    f = fopen(path, "rb");
    if (!f || fread(eh, 1, sizeof eh, f) != sizeof eh || memcmp(eh, "\177ELF", 4))
        unexpected_boundary("title ELF");
#define LE32(p) ((uint32_t)(p)[0] | (uint32_t)(p)[1] << 8 | (uint32_t)(p)[2] << 16 | (uint32_t)(p)[3] << 24)
    table = LE32(eh + 0x1c);
    stride = eh[0x2a] | eh[0x2b] << 8;
    count = eh[0x2c] | eh[0x2d] << 8;
    for (i = 0; i < count; i++) {
        uint32_t vaddr, offset, file_size;
        if (fseek(f, (long)table + i * stride, SEEK_SET) || fread(ph, 1, sizeof ph, f) != sizeof ph)
            unexpected_boundary(name);
        offset = LE32(ph + 4); vaddr = LE32(ph + 8); file_size = LE32(ph + 16);
        if (LE32(ph) == 1 && addr >= vaddr && (uint32_t)size <= file_size && addr - vaddr <= file_size - (uint32_t)size) {
            if (fseek(f, (long)(offset + addr - vaddr), SEEK_SET) || fread(out, 1, (size_t)size, f) != (size_t)size)
                unexpected_boundary(name);
            fclose(f);
            return;
        }
    }
    fclose(f);
    unexpected_boundary(name);
#undef LE32
}
static void title_palette_init(void), title_work_init_all(void), title_fog_init(int);
static void queue_title_text(short, short, const char *);
static void draw_title_text(void);
static void menu_guest_string(uint32_t addr, char *out, size_t cap) {
    size_t i;
    for (i = 0; i + 1 < cap; i++) {
        elf_bytes(addr + (uint32_t)i, out + i, 1, "menu text");
        if (!out[i]) return;
    }
    unexpected_boundary("menu text length");
}
static void menu_read_tables(void) {
    uint32_t row, str;
    int i, j;
    elf_bytes(0x3caed0, mode_nml_tbl, sizeof mode_nml_tbl, "mode_nml_tbl");
    elf_bytes(0x3caed8, mode_sec_tbl, sizeof mode_sec_tbl, "mode_sec_tbl");
    elf_bytes(0x3caec8, enable_mode_tbl, sizeof enable_mode_tbl, "enable_mode_tbl");
    elf_bytes(0x381978, menu_up_tbl, sizeof menu_up_tbl, "menu_up_tbl");
    elf_bytes(0x381988, menu_down_tbl, sizeof menu_down_tbl, "menu_down_tbl");
    elf_bytes(0x3819a8, menu_left_tbl, sizeof menu_left_tbl, "menu_left_tbl");
    elf_bytes(0x381998, menu_right_tbl, sizeof menu_right_tbl, "menu_right_tbl");
    elf_bytes(0x38b000, op_argb_tbl, sizeof op_argb_tbl, "op_argb_tbl");
    elf_bytes(0x38afd0, op_p3_tbl, sizeof op_p3_tbl, "op_p3_tbl");
    elf_bytes(0x381880, cs_menu_001_pos, sizeof cs_menu_001_pos, "cs_menu_001_pos");
    elf_bytes(0x3819f0, cs_menu_pos, sizeof cs_menu_pos, "cs_menu_pos");
    elf_bytes(0x381a18, menu_model_set00_tbl, sizeof menu_model_set00_tbl, "menu_model_set00_tbl");
    elf_bytes(0x381a60, cs_submenu_pos2, sizeof cs_submenu_pos2, "cs_submenu_pos2");
    elf_bytes(0x381a30, cs_submenu_pos3, sizeof cs_submenu_pos3, "cs_submenu_pos3");
    elf_bytes(0x3efdd4, set01_arc_id, sizeof set01_arc_id, "set01_arc_id");
    for (i = 0; i < 3; i++) {
        elf_bytes(0x381910 + 4 * i, &row, 4, "menu_mes_tbl");
        if (row < 0x3e0000 || row >= 0x3f0000) unexpected_boundary("menu text row pointer");
        for (j = 0; j < 2; j++) {
            elf_bytes(row + 4 * j, &str, 4, "menu text pointer");
            if (str < 0x3c0000 || str >= 0x3d0000) unexpected_boundary("menu text pointer range");
            menu_guest_string(str, menu_text[i][j], sizeof menu_text[i][j]);
            menu_text_rows[i][j] = menu_text[i][j];
        }
        menu_mes_tbl[i] = menu_text_rows[i];
    }
    if (enable_mode_tbl[1] != -1 || menu_model_set00_tbl[0].pos >= 3)
        unexpected_boundary("menu table shape");
}
static void menu_init_call(unsigned bit, const char *name) {
    if (menu_init_mask & bit) unexpected_boundary(name);
    menu_init_mask |= bit;
}
void Palette_Init(void) { menu_init_call(1u, "Palette_Init twice"); title_palette_init(); }
void Texture_Init(void) { menu_init_call(2u, "Texture_Init twice"); font_on = 0; }
void Work_init_all(void) {
    menu_init_call(4u, "Work_init_all twice");
    title_work_init_all();
    memset(menu_works, 0, sizeof menu_works);
    menu_work_count = 0;
}
void CS_PauseInit(void) { menu_init_call(8u, "CS_PauseInit twice"); }
void nfInit(s32 arg) { if (arg) unexpected_boundary("nfInit argument"); menu_init_call(16u, "nfInit twice"); }
void camera_init(s32 arg) { if (arg != 4) unexpected_boundary("camera_init argument"); menu_init_call(32u, "camera_init twice"); }
void bg_set(s32 arg) {
    if (arg) unexpected_boundary("menu bg_set argument");
    menu_init_call(64u, "menu bg_set twice");
    bg_type = 0;
    elf_bytes(0x3813d0, &bg_color, 4, "menu bg_color_tbl[0]");
}
void fog_init(s32 arg) { if (arg) unexpected_boundary("menu fog_init argument"); menu_init_call(128u, "fog_init twice"); title_fog_init(0); }
void light_set(s32 arg) { if (arg) unexpected_boundary("light_set argument"); menu_init_call(256u, "light_set twice"); }
void load(s32 arg) {
    if (menu_load_count == 0 && arg != 0x2e) unexpected_boundary("first menu load");
    if (menu_load_count == 1 && arg != 7) unexpected_boundary("second menu load");
    if (menu_load_count >= 2) unexpected_boundary("extra menu load");
    menu_load_count++;
}
void sel_item00_set(void) { menu_init_call(512u, "sel_item00_set twice"); }
void AdjustScreen(s32 arg) { if (arg != 1) unexpected_boundary("AdjustScreen argument"); menu_init_call(1024u, "AdjustScreen twice"); }
void *Pull_work(M2C_UNK parent, M2C_UNK chain, M2C_UNK child) {
    u8 *wk;
    unsigned i;
    if (chain != 3 || (child != 0 && child != 2) || menu_work_count >= 24)
        unexpected_boundary("menu Pull_work request");
    if (child == 0 && parent) unexpected_boundary("root menu work parent");
    if (child == 2) {
        for (i = 0; i < menu_work_count; i++)
            if ((u32)(uintptr_t)menu_works[i] == (u32)parent) break;
        if (i == menu_work_count) unexpected_boundary("child menu work parent");
    }
    wk = menu_works[menu_work_count++];
    return wk;
}
void CpSnd_stream_play(s32 arg) {
    if (arg != 29) unexpected_boundary("menu stream track");
    menu_sound_calls++;
#ifdef PORT_TITLE_AUDIO
    /* The matched MIPS body forwards a0 to sdStreamStartN without reloading it.
       Native C must pass that register value explicitly. */
    if (CS_Option_Work[0xB]) {
        bgm_start_frame = audio_frame_index;
        bgm_start_count++;
        pre_bgm_nonzero = audio_nonzero;
        if (sdStreamStartN(arg)) unexpected_boundary("menu BGM start");
    }
#endif
}
void CpSnd_cm_sd_Req(s32 id, s32 priority) {
    if (priority != 8 || (id != 0x90 && id != 0x92 && id != 0x93 && id != 0x94))
        unexpected_boundary("menu sound request");
    menu_sound_calls++;
#ifdef PORT_TITLE_AUDIO
    if (CS_Option_Work[0xC]) sdRequestN(0x11, (unsigned)id & 0xFFu, priority, 0);
#endif
}
void nfSetColor(s32 arg) { if (arg) unexpected_boundary("menu text colour"); }
void nfDisp(char *s, float x, float y, float z) {
    if (!s || !isfinite(x) || !isfinite(y) || !isfinite(z) || z < 0)
        unexpected_boundary("menu text draw");
    queue_title_text((short)x, (short)y, s);
}
void yes_no_disp_yu(s8 a, s32 b) { (void)a; (void)b; unexpected_boundary("yes/no menu text"); }
static void title_screen_init(void) {
    memset(screen_work, 0, sizeof screen_work);
    work_chain_count[9] = 0; /* screen_init -> Work_chain_init(9), src/screen.c:9 */
}
static void title_bg_set(int type) {
    uint32_t color;
    if (type != 1) unexpected_boundary("bg_set argument");
    elf_bytes(0x3813d0 + 4 * type, &color, sizeof color, "bg_color_tbl");
    bg_type = type;
    bg_color = (s32)color;
    flSetRenderState(0x14, color); /* src/bg.c:7 */
}
static void title_palette_init(void) {
    int i;
    /* Palette_Init 0x145020: AR_free_palette_all, then 16 ColorRam records. */
    memset(color_ram, 0, sizeof color_ram);
    for (i = 0; i < 16; i++) {
        memcpy(color_ram[i], &i, 4);
        color_ram[i][4] = 0x10;
    }
}
static void title_texture_init(void) {
    /* Texture_Init 0x145070 clears prior AR material/model/texture state and FontON. */
    if (title_model.mesh || flCTNum) unexpected_boundary("Texture_Init live resources");
    font_on = 0;
    if (Sys->unk_030 == 0x60) unexpected_boundary("Texture_Init Sys+0x30=0x60");
}
static void title_work_init_all(void) {
    int i;
    /* src/work.c:6: clear chains 0..8, hit check, both players and stack. */
    for (i = 0; i < 9; i++) work_chain_count[i] = 0;
    memset(hitck_state, 0, sizeof hitck_state);
    hitck_free_count = 32; /* Hitck_init 0x2D84B0 */
    memset(player_state, 0, sizeof player_state);
    for (i = 0; i < 2; i++) {
        title_players[i].id = (unsigned char)i;
        title_players[i].opponent = (unsigned char)(1 - i);
        title_players[i].disp_prio = i ? 8 : 0;
        title_players[i].table_offset = (uint32_t)i << 6;
    }
    memset(trans_stack_count, 0, sizeof trans_stack_count);
}
static void title_fog_init(int arg) {
    signed char index;
    if (arg) unexpected_boundary("fog_init argument");
    elf_bytes(0x389e80, &index, 1, "fog_tbl[0]");
    title_fog.index = index;
    title_fog.enabled = index != -1;
    if (title_fog.enabled) {
        unsigned char rgb[3];
        if (index < 0 || index >= 12) unexpected_boundary("fog table index");
        elf_bytes(0x3808a0 + 4 * index, &title_fog.density, 4, "fog density");
        { signed char v; elf_bytes(0x3808d0 + index, &v, 1, "fog intensity"); title_fog.intensity = v; }
        elf_bytes(0x3808e0 + 3 * index, rgb, 3, "fog color");
        title_fog.color = (rgb[0] << 16) | (rgb[1] << 8) | rgb[2];
    }
}
static void title_objects_init(void) {
    unsigned char data[0x40];
    uint32_t insert_target;
    int i;
    elf_bytes(0x3e3810, data, sizeof data, "dm15_00_data");
    elf_bytes(0x3e3850, title_positions, sizeof title_positions, "dm15_00_pos");
    elf_bytes(0x3e38b0, title_alpha_keys, sizeof title_alpha_keys, "dm15_00_maguma01");
    elf_bytes(0x3e38f0, title_color_keys, sizeof title_color_keys, "dm15_00_maguma00");
    elf_bytes(0x39a594, &insert_target, 4, "Pull_work_jmp[1]");
    if (insert_target != 0x2d82b0 || work_free_count < 8)
        unexpected_boundary("dm15 Pull_work insertion or pool");
    for (i = 0; i < 8; i++) {
        /* Flip-702 and flip-760 RAM: root 22 occupies a pool slot but is not
           linked into Work_chain_top[1] and keeps work+2 clear. */
        if (i == 5) {
            if (data[i * 8] != 22) unexpected_boundary("inactive title root");
            title_objects[i].active = 0;
            memcpy(title_objects[i].data, data + i * 8, 8);
            { int16_t id = 22; memcpy(title_objects[i].work + 0x88, &id, 2); }
            work_free_count--;
            continue;
        }
        /* dm15_00_set 0x358700: Pull_work(0, data[7] ? 0 : 1, 1). */
        title_objects[i].group = data[i * 8 + 7] ? 0 : 1;
        title_objects[i].slot = (unsigned char)work_chain_count[title_objects[i].group]++;
        title_objects[i].active = 1;
        memcpy(title_objects[i].data, data + i * 8, 8);
        title_objects[i].work[2] = 0;
        title_objects[i].work[3] = title_objects[i].group;
        title_objects[i].work[0x20] = data[i * 8 + 1];
        title_objects[i].work[0x21] = data[i * 8 + 2];
        title_objects[i].work[0x22] = data[i * 8];
        title_objects[i].work[0x23] = data[i * 8 + 3];
        title_objects[i].work[1] = data[i * 8 + 4];
        { int16_t id = (signed char)data[i * 8]; memcpy(title_objects[i].work + 0x88, &id, 2); }
        { int v = data[i * 8 + 7]; memcpy(title_objects[i].work + 0x98, &v, 4); }
        work_free_count--;
    }
}
static void title_camera_init(void) {
    float target[12], scale, angle;
    uint32_t arg_bits;
    float arg;
    int i;
    elf_bytes(0x3e37c0, target, sizeof target, "demo_wait_pos_tar");
    memcpy(cam_w, target, 6 * sizeof(float));
    arg_bits = 0x3ef5be0b; memcpy(&arg, &arg_bits, 4);
    scale = atanf(0.75f * tanf(arg)) * 180.0f / 3.1415927f * 2.0f;
    cam_w[0x30 / 4] = scale;
    cam_w[0x34 / 4] = cam_w[0x38 / 4] = 0;
    for (i = 0; i < 6; i++) cam_w[i] *= 10.0f;
    memcpy(&cam_w[0x40 / 4], &target[6], 6 * sizeof(float));
    arg_bits = 0x3f490fdb; memcpy(&arg, &arg_bits, 4);
    angle = atanf(0.75f * tanf(arg)) * 180.0f / 3.1415927f * 2.0f;
    cam_w[0x70 / 4] = angle;
    cam_w[0x74 / 4] = cam_w[0x78 / 4] = cam_w[0x7c / 4] = 0;
    Sys->unk_000[3] = Sys->unk_000[4] = 0;
}
static unsigned char *read_asset(const char *path, size_t *size) {
    FILE *f = fopen(path, "rb");
    long n;
    unsigned char *data;
    if (!f || fseek(f, 0, SEEK_END) || (n = ftell(f)) <= 0 ||
        fseek(f, 0, SEEK_SET) || !(data = malloc((size_t)n)) ||
        fread(data, 1, (size_t)n, f) != (size_t)n || fclose(f)) {
        fprintf(stderr, "title_slice: cannot read asset %s\n", path);
        exit(2);
    }
    *size = (size_t)n;
    return data;
}
static void load_title_resources(void) {
    const char *pmd = getenv("PORT_TITLE_PMD"), *ptx = getenv("PORT_TITLE_PTX");
    const char *font = getenv("PORT_TITLE_FONT_PTX");
    const char *pvc = getenv("PORT_TITLE_PVC");
    unsigned char *model_bytes, *tex_bytes;
    size_t model_size, tex_size, color_size, color_offset;
    int pictures, i;
    if (!pmd) pmd = "../try/scratch/p71/title.pmd";
    if (!ptx) ptx = "../try/scratch/p71/title.ptx";
    if (!font) font = "../try/scratch/p79/font.ptx";
    if (!pvc) pvc = "../try/scratch/p82/title_colors.pvc";
    model_bytes = read_asset(pmd, &model_size);
    tex_bytes = read_asset(ptx, &tex_size);
    if (!port_load_pmd(model_bytes, model_size, &title_model) ||
        title_model.n_mesh != 46 || title_model.n_mat != 21 || title_model.n_tex != 19)
        unexpected_boundary("title PMD shape");
    title_color_bytes = read_asset(pvc, &color_size);
    uint32_t color_meshes = 0;
    if (color_size >= 8) memcpy(&color_meshes, title_color_bytes + 4, 4);
    if (color_size < 8 || memcmp(title_color_bytes, "PVC1", 4) ||
        color_meshes != title_model.n_mesh)
        unexpected_boundary("title vertex color header");
    color_offset = 8;
    for (i = 0; i < 46; i++) {
        uint32_t count;
        if (color_offset > color_size || color_size - color_offset < 4)
            unexpected_boundary("title vertex color count");
        memcpy(&count, title_color_bytes + color_offset, 4);
        color_offset += 4;
        if (count != title_model.mesh[i].n_vtx || count > (color_size - color_offset) / 4)
            unexpected_boundary("title vertex color shape");
        title_vertex_colors[i] = title_color_bytes + color_offset;
        color_offset += (size_t)count * 4;
    }
    if (color_offset != color_size) unexpected_boundary("title vertex color trailing data");
    pictures = port_load_ptx_file(ptx, title_handles, 12);
    if (pictures != 12) unexpected_boundary("title PTX shape");
    for (i = 0; i < pictures; i++) if (!title_handles[i]) unexpected_boundary("title PTX handle");
    /* The PTX export retains 0..255 TIM2 CLUT alpha. The reached GS TEXR
       samples use 0..128 (opaque 255 -> 128), as for direct CT32 textures. */
    for (i = 0; i < pictures; i++) {
        unsigned palette = title_handles[i] >> 16;
        PLContext pc;
        if (!palette || !flLockPalette(NULL, palette, &pc, 0) ||
            pc.width != 256 || pc.height != 1 || pc.bpp != 4 || !pc.ptr)
            unexpected_boundary("title palette alpha shape");
        flPS2ConvertAlpha(pc.ptr, 256, 1);
        if (!flUnlockPalette(palette)) unexpected_boundary("title palette alpha unlock");
    }
    if (port_load_ptx_file(font, &title_font_handle, 1) != 1 || !title_font_handle)
        unexpected_boundary("title system font PTX");
    /* AMO material +0x100 selects a texture record; AR_set_material then uses
       that record's index through TexCtrlWork/TexWork. PMD exports before
       TD-116 hold the +0x34 flag (1) instead of that index, so retain the 21 ordinals verified in guest RAM at flip 760. */
    static const unsigned char material_record[21] = {
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 18, 17
    };
    /* MaterialWork+0x44 at flip 760 names the live flTexture handle. The
       GS TEX0/decoded texture trace maps those handles to PTX pictures;
       TexWork's upload order differs from the PMD texture-record order.
       Handles 9/10 were not resident or sampled in the reached frame. */
    static const unsigned char material_picture[21] = {
        11, 5, 5, 7, 9, 10, 8, 8, 9, 0, 0, 0, 0xff, 0xff, 0xff, 5, 3, 4, 6, 6, 4
    };
    for (i = 0; i < 21; i++) {
        unsigned rec = material_record[i], picture;
        if (rec >= title_model.n_tex || (title_model.mat[i].texture != 1 &&
            title_model.mat[i].texture != (int32_t)title_model.tex[rec].index))
            unexpected_boundary("title material AMO record");
        picture = material_picture[i];
        if (picture != 0xff) {
            if (picture >= 12) unexpected_boundary("title material picture");
            title_model.mat[i].handle = title_handles[picture];
            bound_materials++;
        }
    }
    resource_hash = hash_state(UINT64_C(14695981039346656037), model_bytes, model_size);
    resource_hash = hash_state(resource_hash, tex_bytes, tex_size);
    resource_hash = hash_state(resource_hash, title_color_bytes, color_size);
    { size_t font_size; unsigned char *font_bytes = read_asset(font, &font_size);
      resource_hash = hash_state(resource_hash, font_bytes, font_size);
      free(font_bytes); }
    resource_hash = hash_state(resource_hash, &bound_materials, sizeof bound_materials);
    resource_hash = hash_state(resource_hash, material_record, sizeof material_record);
    resource_hash = hash_state(resource_hash, material_picture, sizeof material_picture);
    for (i = 0; i < 21; i++)
        resource_hash = hash_state(resource_hash, &title_model.mat[i].handle, sizeof title_model.mat[i].handle);
    for (i = 0; i < 12; i++) {
        FLTexture *t = &flTexture[(title_handles[i] & 0xffff) - 1];
        resource_hash = hash_state(resource_hash, &t->width, sizeof t->width);
        resource_hash = hash_state(resource_hash, &t->height, sizeof t->height);
        resource_hash = hash_state(resource_hash, &t->psm, sizeof t->psm);
    }
    printf("title_slice: title assets: 46 meshes, 21 materials, 19 texture records, %d pictures, %u bound materials\n", pictures, bound_materials);
    free(model_bytes); free(tex_bytes);
}
s32 TitleLogoDispInit(void) {
    if (logo_init++) unexpected_boundary("TitleLogoDispInit again");
    init_step("screen_init", 1);
    title_screen_init();
    init_step("bg_set(1)", 2);
    title_bg_set(1);
    init_step("Palette_Init", 4);
    title_palette_init();
    init_step("Texture_Init", 8);
    title_texture_init();
    init_step("Work_init_all", 16);
    title_work_init_all();
    init_step("fog_init(0)", 32);
    title_fog_init(0);
    init_step("load_set(0x11): AFS02 263/264", 64);
    load_title_resources();
    init_step("dm15_00_set", 128);
    title_objects_init();
    init_step("camera fields", 256);
    title_camera_init();
    return 0;
}
void screen_fade_set(s32 color, s32 frames, s32 mode) {
    if (color != -1 || !((frames == 0x28 && mode == 0) || (frames == 0xA && mode == 1)))
        unexpected_boundary("screen_fade_set arguments");
    screen_work[0] = 1; screen_work[1] = mode; screen_work[2] = color;
    screen_work[3] = screen_work[4] = frames; screen_work[5] = 0;
    fade_calls++;
}
static void queue_title_text(short x, short y, const char *s) {
    size_t n = strlen(s);
    if (queued_text_count >= 4 || n >= sizeof queued_text[0].text)
        unexpected_boundary("title GTrPrint queue");
    queued_text[queued_text_count].x = x;
    queued_text[queued_text_count].y = y;
    memcpy(queued_text[queued_text_count++].text, s, n + 1);
}
void demo_insert_disp(void) {
    char s[32];
    overlay_calls++;
    if (--insert_timer == 0) {
        insert_flag = 1 - insert_flag;
        insert_timer = insert_flag ? 20 : 15;
    }
    if (insert_timer < 1 || insert_timer > 20 || (insert_flag != 0 && insert_flag != 1))
        unexpected_boundary("demo_insert_disp phase");
    if (insert_flag) {
        elf_bytes(0x3d2890, s, 19, "PRESS START BUTTON");
        queue_title_text(0xc2, 0x160, s);
    }
}
void demo_credit_disp(void) { overlay_calls++; }
void patch_version_disp(void) { overlay_calls++; }
static uint32_t work_u32(const unsigned char *w, int off) {
    uint32_t v; memcpy(&v, w + off, 4); return v;
}
static void work_put_u32(unsigned char *w, int off, uint32_t v) { memcpy(w + off, &v, 4); }
static float work_float(const unsigned char *w, int off) {
    float v; memcpy(&v, w + off, 4); return v;
}
static void work_put_float(unsigned char *w, int off, float v) { memcpy(w + off, &v, 4); }
static int16_t work_s16(const unsigned char *w, int off) {
    int16_t v; memcpy(&v, w + off, 2); return v;
}
static void work_put_s16(unsigned char *w, int off, int16_t v) { memcpy(w + off, &v, 2); }
static float key_lerp(float before, float after, int t, int start, int end) {
    if (end <= start) unexpected_boundary("dm15 animation key span");
    return before + (float)(t - start) * ((after - before) / (float)(end - start));
}
static void title_object_move(int index) {
    unsigned char *w = title_objects[index].work;
    int type = w[0x20], phase = w[4], i;
    float angle;
    if (!title_objects[index].active || type > 7 || Sys->unk_000[0x2f] != 1)
        unexpected_boundary("dm15_00_00 object or title mode");
    frame_object_calls[index]++;
    if (phase == 0) {
        for (i = 0; i < 3; i++) work_put_float(w, 0x30 + 4 * i, title_positions[type][i]);
        if (type == 4) {
            work_put_float(w, 0x30, 34.0f);
            work_put_float(w, 0x34, -74.25f);
        }
        work_put_u32(w, 0x28, work_u32(w, 0x28) | 1);
        if (work_u32(w, 0x98)) {
            for (i = 0; i < 3; i++) work_put_float(w, 0x30 + 4 * i, work_float(w, 0x30 + 4 * i) * 10.0f);
            for (i = 0; i < 3; i++) work_put_float(w, 0x48 + 4 * i, 10.0f);
            work_put_float(w, 0x80, 360.0f);
            work_put_u32(w, 0x28, work_u32(w, 0x28) | 0x14);
        }
        if (type == 1) {
            for (i = 0; i < 3; i++) work_put_float(w, 0x64 + 4 * i, title_color_keys[0].value[i]);
            work_put_u32(w, 0x28, work_u32(w, 0x28) | 0x4401);
            work_put_float(w, 0x100, 0.0f);
            work_put_u32(w, 0x104, 0);
            title_sound_requests += 2; /* CpSnd_sl_vo_Req(4,8,0), then (1,8,0) */
#ifdef PORT_TITLE_AUDIO
            if (CS_Option_Work[0xC]) {
                sdRequestN(0x33, 4, 8, 0);
                sdRequestN(0x33, 1, 8, 0);
            }
#endif
        } else if (type == 2) {
            work_put_float(w, 0x60, title_alpha_keys[0].value);
            work_put_u32(w, 0x28, work_u32(w, 0x28) | 0x20);
        } else if (type == 6 || type == 7) {
            w[0x26] = w[0x27] = 1;
            for (i = 0; i < 3; i++) work_put_float(w, 0x64 + 4 * i, 0.99f);
            work_put_u32(w, 0x28, work_u32(w, 0x28) | 0x440);
            if (type == 6) work_put_s16(w, 0x1c, 0x30);
        }
        w[4] = w[2] = 1;
        return;
    }
    if (phase != 1) unexpected_boundary("dm15_00_00 phase");
    if (type == 1 || type == 2) {
        int16_t t = work_s16(w, 0x1c) + 1;
        int stage = (signed char)w[7];
        if (stage < 0 || stage >= 7) unexpected_boundary("dm15 animation stage");
        work_put_s16(w, 0x1c, t);
        if (t >= title_color_keys[stage].time) {
            stage++;
            if (title_color_keys[stage].time == 9999) { stage = 1; t = 1; work_put_s16(w, 0x1c, t); }
            w[7] = (unsigned char)stage;
        }
        if (stage == 0) unexpected_boundary("dm15 animation initial key");
        if (type == 1) {
            for (i = 0; i < 3; i++)
                work_put_float(w, 0x64 + 4 * i,
                    key_lerp(title_color_keys[stage - 1].value[i], title_color_keys[stage].value[i],
                             t, title_color_keys[stage - 1].time, title_color_keys[stage].time));
            { float cycle = work_float(w, 0x100) + 0.001953125f;
              if (cycle >= 1.0f) cycle -= 1.0f;
              work_put_float(w, 0x100, cycle); }
        } else {
            work_put_float(w, 0x60,
                key_lerp(title_alpha_keys[stage - 1].value, title_alpha_keys[stage].value,
                         t, title_alpha_keys[stage - 1].time, title_alpha_keys[stage].time));
        }
    } else if (type == 6) {
        int16_t timer = work_s16(w, 0x1c) - 1;
        float value = work_float(w, 0x64);
        if (w[5] == 0) {
            if (timer <= 0) { timer = 0x30; w[5] = 1; value = 0.0f; }
            else value -= 0.020833334f;
        } else if (w[5] == 1) {
            if (timer <= 0) { timer = 0x30; w[5] = 0; value = 0.99f; }
            else value += 0.020833334f;
        } else unexpected_boundary("dm15 type6 phase");
        work_put_s16(w, 0x1c, timer);
        for (i = 0; i < 3; i++) work_put_float(w, 0x64 + 4 * i, value);
    }
    if (work_u32(w, 0x98)) {
        angle = work_float(w, 0x80) - 0.6f;
        if (angle <= 360.0f) angle += 360.0f;
        work_put_float(w, 0x80, angle);
    }
}
s32 TitleLogoCamMove(void) {
    cam_w[6] += 0.6f;
    if (cam_w[6] >= 360.0f) cam_w[6] -= 360.0f;
    cam_w[1] = (860.0f + 250.0f * cosf((cam_w[6] * 3.1415927f) / 180.0f)) * 10.0f;
    camera_moves++;
    frame_camera_calls++;
    return 0;
}
void Work_move(s32 chain) {
    int i, visited = 0;
    if (Sys->unk_000[0] == 3 && (chain == 3 || chain == 5)) {
        menu_work_moves++;
        return;
    }
    if (chain != 0 && chain != 1) unexpected_boundary("Work_move chain");
    frame_work_calls[chain]++;
    work_moves++;
    for (i = 0; i < 8; i++) if (title_objects[i].group == chain && title_objects[i].active) {
        title_object_move(i);
        visited++;
    }
    if (visited != work_chain_count[chain]) unexpected_boundary("Work_move chain count");
}
void draw_AdDemo(void);
void draw_ambience_set(float value) {
    if (value != 1.0f) unexpected_boundary("draw_ambience_set");
    draw_init_calls++;
}
void draw_bilinear_set(int on) {
    if (on != 1) unexpected_boundary("draw_bilinear_set");
    /* The guest clears its filter-disable bit, while the host sampler uses
       the set bit for linear filtering. Reached GS title draws are linear. */
    flSetRenderState(0x61, 0x10000);
}
s32 cpSetTrnslMode(int a, int b) {
    if (a != 4 || b != 5) unexpected_boundary("cpSetTrnslMode");
    flSetRenderState(0xD, 0);
    return flSetRenderState(0x5D, 0x32); /* matched 4,5 branch */
}
void camera_set_on_ad_demo_grid(int index) {
    if (index < 0 || index > 3) unexpected_boundary("camera_set_on_ad_demo_grid");
    draw_camera_grid = index;
}
void camera_set_on_demo_grid(int index) {
    if (Sys->unk_000[0] != 3 || (index != 0 && index != 1))
        unexpected_boundary("camera_set_on_demo_grid");
    draw_camera_grid = index;
}
void camera_set_on_cockpit_grid(void) { draw_camera_grid = -1; }
static int project_title(int obj, const PortPmdVtx *src, const unsigned char *color, PortVtx *out) {
    /* draw_work_model_sub: scale, Y rotation (flag 4), then translation. */
    const unsigned char *w = title_objects[obj].work;
    int root = work_s16(w, 0x88);
    const float *c;
    float eye[3], forward[3], right[3], up[3], rel[3];
    float len, dot, depth, fov, scale, pos[3], angle = 0, s = 0, co = 1;
    unsigned flags = work_u32(w, 0x28);
    int k;
    if (draw_camera_grid < 0 || draw_camera_grid > 1) unexpected_boundary("title camera grid with work");
    c = cam_w + (draw_camera_grid * 0x40 / 4);
    for (k = 0; k < 3; k++) eye[k] = c[k];
    for (k = 0; k < 3; k++) forward[k] = c[3 + k] - eye[k];
    len = sqrtf(forward[0]*forward[0] + forward[1]*forward[1] + forward[2]*forward[2]);
    if (len < 0.001f) unexpected_boundary("title camera direction");
    for (k = 0; k < 3; k++) forward[k] /= len;
    if (fabsf(forward[1]) > 0.99f) {
        right[0] = 1; right[1] = right[2] = 0;
    } else {
        right[0] = -forward[2]; right[1] = 0; right[2] = forward[0];
        len = sqrtf(right[0]*right[0] + right[2]*right[2]);
        right[0] /= len; right[2] /= len;
    }
    up[0] = right[1]*forward[2] - right[2]*forward[1];
    up[1] = right[2]*forward[0] - right[0]*forward[2];
    up[2] = right[0]*forward[1] - right[1]*forward[0];
    if (flags & ~0x4475u) { fprintf(stderr, "title_slice: object %d flags %#x\n", obj, flags); unexpected_boundary("title work transform flags"); }
    if (flags & 4) {
        angle = work_float(w, 0x80) * (3.1415927f / 180.0f);
        s = sinf(angle); co = cosf(angle);
    }
    for (k = 0; k < 3; k++) {
        scale = work_float(w, 0x48 + 4*k);
        if (!(flags & 0x10)) scale = 1;
        float local = src->pos[k];
        /* Node world matrices at 0x4BB8E0: root 1 translates Z by -55,
           root 2 translates Y by 1 before the work scale/rotation. */
        if (root == 1 && k == 2) local -= 55.0f;
        if (root == 2 && k == 1) local += 1.0f;
        pos[k] = local * scale;
    }
    rel[0] = co * pos[0] + s * pos[2] + work_float(w, 0x30) - eye[0];
    rel[1] = pos[1] + work_float(w, 0x34) - eye[1];
    rel[2] = -s * pos[0] + co * pos[2] + work_float(w, 0x38) - eye[2];
    depth = rel[0]*forward[0] + rel[1]*forward[1] + rel[2]*forward[2];
    if (depth <= 1.0f) return 0;
    fov = c[0x30/4];
    if (fov < 1 || fov > 179) unexpected_boundary("title camera FOV");
    /* flPS2VIEWPROJ at 0x4553F0 gives x=320, y=-160 for the
       73.7398-degree grid: viewport factors 240 and 120 times cot(fov/2). */
    dot = 1.0f / tanf(fov * 3.1415927f / 360.0f) / depth;
    if (!isfinite(dot)) unexpected_boundary("title camera projection");
    out->x = 320.0f + (rel[0]*right[0] + rel[1]*right[1] + rel[2]*right[2]) * dot * 240.0f;
    /* Guest field Y is doubled when the 224-line target is presented. */
    out->y = 224.0f - (rel[0]*up[0] + rel[1]*up[1] + rel[2]*up[2]) * dot * 240.0f;
    /* camera_set_on_ad_demo_grid uses near=0.1, far=120000 and GS Z scale
       16777000: capture q=.00355872 emits Z=5956 (=1677700*q-14). */
    out->z = 1677700.0f / depth - 14.0f;
    out->q = 1.0f / depth;
    out->s = src->st[0]; out->t = src->st[1];
    for (k = 0; k < 3; k++) {
        float fade = (flags & 0x400) ? work_float(w, 0x64 + 4*k) : 1.0f;
        if (!isfinite(fade) || fade < 0.0f || fade > 1.0f)
            unexpected_boundary("title work color fade");
        out->c[k] = (unsigned char)((color ? color[k] * 0.5f : 128.0f) * fade);
    }
    {
        float fade = (flags & 0x20) ? work_float(w, 0x60) : 1.0f;
        if (!isfinite(fade) || fade < 0.0f || fade > 1.0f)
            unexpected_boundary("title work alpha fade");
        out->c[3] = (unsigned char)((color ? color[3] * 0.5f : 128.0f) * fade);
    }
    return 1;
}
static int title_vertex_color_mesh(int mesh) {
    /* flip-760 flPS2Clay+0xC: these clays use shader state 0x2C040
       (unlit vertex colour); the other reached clays use 0x24002. */
    return mesh == 0 || (mesh >= 23 && mesh <= 43 && mesh != 32);
}
void draw_work_model(int chain) {
    /* Flip-760 GS draws 1477-1486: title materials 9 and 2 use context-2
       additive ALPHA/TEST after the ordinary logo and stone passes. */
    static const PortGsCtx title_additive = { (0x80LL << 32) | 0x29, 0x5000F };
    int obj, mi, tri, k;
    if (draw_menu_callback) {
        if (!((chain == 5 && draw_camera_grid == -1) ||
              (chain == 3 && draw_camera_grid == 0) ||
              (chain == 4 && draw_camera_grid == 1) ||
              (chain == 6 && draw_camera_grid == -1))) {
            fprintf(stderr, "title_slice: menu chain %d grid %d\n", chain, draw_camera_grid);
            unexpected_boundary("menu draw model routing");
        }
        menu_model_boundaries++;
        if (chain == 6) menu_draw_calls++;
        return;
    }
    if (chain < 0 || chain > 5) unexpected_boundary("draw_work_model chain");
    model_draw_calls++;
    for (obj = 0; obj < 8; obj++) if (title_objects[obj].group == chain && title_objects[obj].active) {
        const unsigned char *w = title_objects[obj].work;
        if (!w[2]) continue;
        /* RootIDWork at 0x49D7E0 points root 0 to the 23 logo meshes,
           while roots 1..23 each refer to mesh root-1 (flip-760 RAM). */
        mi = (int)work_s16(w, 0x88);
        if (mi < 0 || mi > 23) unexpected_boundary("title root index");
        { int mesh_first = mi ? mi - 1 : 23;
          int mesh_last = mi ? mi - 1 : 45;
          for (mi = mesh_first; mi <= mesh_last; mi++) {
          PortPmdMesh *mesh = &title_model.mesh[mi];
          for (tri = 0; tri < (int)mesh->n_tri; tri++) {
            PortPmdTri *t = &mesh->tri[tri];
            PortPmdMat *mat;
            PortVtx v[3];
            unsigned char sampler[256];
            const void *tex = NULL;
            if (t->material >= title_model.n_mat) unexpected_boundary("title material index");
            mat = &title_model.mat[t->material];
            if (!mat->handle) unexpected_boundary("unreached title material texture");
            for (k = 0; k < 3; k++) {
                const unsigned char *color = title_vertex_color_mesh(mi) ? title_vertex_colors[mi] + 4 * t->v[k] : NULL;
                if (!project_title(obj, &mesh->vtx[t->v[k]], color, &v[k])) break;
            }
            if (k != 3) continue;
            /* The reached GS stream includes triangles wholly beyond the
               target; raster scissor, rather than screen-coordinate tests,
               decides whether they affect native pixels. */
            projected_triangles++;
            if ((v[0].x >= 0 && v[0].x < 640 && v[0].y >= 0 && v[0].y < 448) ||
                (v[1].x >= 0 && v[1].x < 640 && v[1].y >= 0 && v[1].y < 448) ||
                (v[2].x >= 0 && v[2].x < 640 && v[2].y >= 0 && v[2].y < 448)) onscreen_triangles++;
            if (mat->handle) {
                if (port_sampler_size() > sizeof sampler || !port_bind_texture(mat->handle, sampler))
                    unexpected_boundary("title material sampler");
                tex = sampler;
            }
            if (t->material == 2 || t->material == 9) port_draw_triangle_x(v, tex, 0, &title_additive);
            else port_draw_triangle(v, tex);
          }
          }
        }
    }
}
void GameTransSet(s32 *fn) {
    if (fn != (s32 *)draw_AdDemo && !(Sys->unk_000[0] == 3 && fn == (s32 *)draw_dm23))
        unexpected_boundary("GameTransSet callback");
    draws++;
    scheduled_draw = (void (*)(void))fn;
}
s32 copyright_disp(void) {
    char line[56];
    const uint32_t addr[3] = {0x3d27f0, 0x3d2810, 0x3d2840};
    int i;
    if (Sys->unk_000[0x2f] != 1) unexpected_boundary("copyright_disp branch");
    for (i = 0; i < 3; i++) {
        int n = i == 0 ? 24 : i == 1 ? 46 : 10;
        elf_bytes(addr[i], line, n + 1, "copyright string");
        if (line[n]) unexpected_boundary("copyright terminator");
        queue_title_text(8, (short)(0x180 + 0x10*i), line);
    }
    copyright_calls++;
    return 0;
}
static void draw_title_text(void) {
    int i, old_handle = flCTH;
    for (i = 0; i < queued_text_count; i++) {
        const unsigned char *s = (const unsigned char *)queued_text[i].text;
        int x = queued_text[i].x, y = queued_text[i].y - 16;
        while (*s) {
            unsigned code = *s++;
            FLPSSprT p;
            if (code == '^') {
                if (*s != 'J') unexpected_boundary("title font escape");
                s++; code = 0x86; /* FontPut: '^' + 'J' + 0x3C. */
            }
            if (code < 0x20 || code >= 0x90) unexpected_boundary("title font glyph");
            code -= 0x20;
            memset(&p, 0, sizeof p);
            p.x0 = (float)x; p.y0 = (float)y;
            /* GS capture at flip 759: legal font Z=1,863,988 with ZOpe=1. */
            p.z0 = p.z1 = 1.0f - 2.0f * 1863988.0f / 16777000.0f;
            p.q0 = p.q1 = 1.0f;
            p.x1 = (float)(x + 16); p.y1 = (float)(y + 14);
            p.col = 0xffffff00; /* font_atrb_tbl[9] colour 4: yellow. */
            p.s0 = (float)(code & 15) / 16.0f;
            p.t0 = (float)(code >> 4) / 16.0f;
            p.s1 = p.s0 + 1.0f / 16.0f;
            p.t1 = p.t0 + 1.0f / 16.0f;
            flCTH = (int)title_font_handle;
            if (!flps0F00(&p)) unexpected_boundary("title font draw");
            x += 14; /* font_atrb_tbl[9] advance. */
        }
    }
    flCTH = old_handle;
}
static void title_fade_move(void) {
    unsigned alpha;
    if (!screen_work[0]) return;
    if (!((screen_work[1] == 0 && screen_work[4] == 40) ||
          (screen_work[1] == 1 && screen_work[4] == 10)) || screen_work[3] < 0)
        unexpected_boundary("title fade state");
    if (screen_work[3]) screen_work[3]--;
    if (screen_work[1] == 0 && !screen_work[3]) { screen_work[0] = 0; return; }
    alpha = (unsigned)((screen_work[1] ? screen_work[4] - screen_work[3] : screen_work[3]) * 255 / screen_work[4]);
    screen_work[2] = (s32)(0x00ffffffu | alpha << 24);
}
static void title_fade_draw(void) {
    uint32_t *pixels = port_framebuffer();
    unsigned alpha = (unsigned)screen_work[2] >> 24;
    size_t i, n = (size_t)flWidth * (size_t)flHeight;
    if (!screen_work[0] || !alpha) return;
    for (i = 0; i < n; i++) {
        unsigned char *p = (unsigned char *)&pixels[i];
        int k;
        for (k = 0; k < 3; k++) p[k] = (unsigned char)((p[k] * (255 - alpha) + 255 * alpha + 127) / 255);
    }
}
s32 CreditSd(M2C_UNK arg) {
    if (arg != 1) unexpected_boundary("CreditSd argument");
    sound_calls++;
#ifdef PORT_TITLE_AUDIO
    if (CS_Option_Work[0xC]) {
        sdRequestN(0x11, 0x92, 8, 0);
        sdRequestN(0x11, 0x7D, 8, 0); /* Rnd() is fixed to zero in this slice. */
    }
#endif
    return 0;
}

static uint64_t hash_state(uint64_t h, const void *data, size_t n) {
    const unsigned char *p = data;
    size_t i;
    for (i = 0; i < n; i++) { h ^= p[i]; h *= UINT64_C(1099511628211); }
    return h;
}

typedef struct {
    u8 sys[0x204], psw[0x50];
    uint64_t flip;
} TitleFixture;

static void fixture_error(const char *reason) {
    fprintf(stderr, "title_slice: invalid title fixture: %s\n", reason);
    exit(2);
}

static void fixture_line(FILE *f, const char *key, char *out, size_t cap) {
    size_t n, k = strlen(key);
    if (!fgets(out, (int)cap, f)) fixture_error("missing field");
    n = strlen(out);
    if (n && out[n - 1] == '\n') out[--n] = 0;
    else if (!feof(f)) fixture_error("field too long");
    if (n && out[n - 1] == '\r') out[--n] = 0;
    if (n <= k || strncmp(out, key, k) || out[k] != '=') fixture_error("field name or order");
    memmove(out, out + k + 1, n - k);
}

static uint64_t fixture_number(const char *s, int base) {
    char *end;
    unsigned long long v;
    if (!*s || *s == '-' || *s == '+') fixture_error("numeric value");
    errno = 0;
    v = strtoull(s, &end, base);
    if (errno || *end) fixture_error("numeric value");
    return (uint64_t)v;
}

static int hex_digit(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    fixture_error("non-hex byte");
    return 0;
}

static void fixture_bytes(const char *s, u8 *out, size_t n) {
    size_t i;
    if (strlen(s) != 2 * n) fixture_error("byte length");
    for (i = 0; i < n; i++) out[i] = (u8)((hex_digit(s[2*i]) << 4) | hex_digit(s[2*i+1]));
}

static uint64_t fixture_read_number(FILE *f, const char *key, int base, char *line, size_t cap) {
    fixture_line(f, key, line, cap);
    return fixture_number(line, base);
}

static void load_fixture(const char *path, TitleFixture *fixture) {
    char line[1200];
    uint64_t sys_hash, psw_hash;
    FILE *f = fopen(path, "rb");
    if (!f) { fprintf(stderr, "title_slice: cannot open title fixture %s\n", path); exit(2); }
    fixture_line(f, "format", line, sizeof line);
    if (strcmp(line, "p70-title-entry-v1")) fixture_error("format version");
    fixture->flip = fixture_read_number(f, "flip", 10, line, sizeof line);
    if (!fixture->flip) fixture_error("capture flip");
    if (fixture_read_number(f, "sys_ptr", 16, line, sizeof line) != 0x49D370 ||
        fixture_read_number(f, "sys_addr", 16, line, sizeof line) != 0x3F2570 ||
        fixture_read_number(f, "sys_size", 10, line, sizeof line) != sizeof fixture->sys ||
        fixture_read_number(f, "psw_addr", 16, line, sizeof line) != 0x49D5D0 ||
        fixture_read_number(f, "psw_size", 10, line, sizeof line) != sizeof fixture->psw)
        fixture_error("guest addresses or sizes");
    sys_hash = fixture_read_number(f, "sys_hash", 16, line, sizeof line);
    psw_hash = fixture_read_number(f, "psw_hash", 16, line, sizeof line);
    fixture_line(f, "sys_hex", line, sizeof line);
    fixture_bytes(line, fixture->sys, sizeof fixture->sys);
    fixture_line(f, "psw_hex", line, sizeof line);
    fixture_bytes(line, fixture->psw, sizeof fixture->psw);
    {   /* P65 captures append plw_addr/plw_size/plw_hash (player_work, 0xBA0 bytes); only that tail is allowed */
        int c = fgetc(f);
        if (c != EOF) {
            ungetc(c, f);
            if (fixture_read_number(f, "plw_addr", 16, line, sizeof line) != 0x481780 ||
                fixture_read_number(f, "plw_size", 10, line, sizeof line) != 0xBA0)
                fixture_error("plw address or size");
            (void)fixture_read_number(f, "plw_hash", 16, line, sizeof line);
            if (fgetc(f) != EOF) fixture_error("trailing data");
        }
    }
    if (ferror(f) || fclose(f)) fixture_error("read failure");
    if (hash_state(UINT64_C(14695981039346656037), fixture->sys, sizeof fixture->sys) != sys_hash ||
        hash_state(UINT64_C(14695981039346656037), fixture->psw, sizeof fixture->psw) != psw_hash)
        fixture_error("content hash");
    if (fixture->sys[0] != 1 || fixture->sys[1] != 5 || fixture->sys[2] != 0 ||
        fixture->sys[0x30] != 0x40 || (fixture->psw[5] & 0x80) || (fixture->psw[25] & 0x80))
        fixture_error("title-entry state");
}

static void import_fixture(const TitleFixture *fixture) {
    const u8 *s = fixture->sys, *p = fixture->psw;
    size_t i;
    /* These are the guest bytes read or cleared by MainDemo and demo_wait00/01/02.
       The rest of guest SystemWork includes unmapped fields and is not copied. */
    for (i = 0; i < 8; i++) Sys->unk_000[i] = (s8)s[i];
    M2C_FIELD(Sys, s16 *, 8) = (s16)((u16)s[8] | ((u16)s[9] << 8));
    Sys->unk_000[0x26] = (s8)s[0x26];
    Sys->unk_030 = (s8)s[0x30];
    Sys->unk_000[0x2f] = (s8)s[0x2f];
    Sys->unk_03B[0xB] = (s8)s[0x46];
    Sys->unk_03B[0x1D] = (s8)s[0x58];
    Sys->unk_03B[0x1F] = (s8)s[0x5A];
    Psw[2] = (u16)p[4] | ((u16)p[5] << 8);
    Psw[12] = (u16)p[24] | ((u16)p[25] << 8);
}

static uint64_t run(const TitleFixture *fixture, int emit) {
    uint64_t h = UINT64_C(14695981039346656037);
    const char *out_dir = getenv("PORT_TITLE_FRAMES_DIR");
    const char *compare_dir = getenv("PORT_TITLE_COMPARE_DIR");
    const char *raw = getenv("PORT_TITLE_RAW");
    const char *gpu = getenv("PORT_GPU");
    const char *input = getenv("PORT_TITLE_START_PROBE");
    int input_probe = input && *input && *input != '0';
    const char *prior_path = getenv("PORT_TITLE_PRIOR_RGBA");
    unsigned char *prior;
    size_t prior_size;
    int frame;
    if (!prior_path) prior_path = "../try/scratch/p75/later_702.rgba";
    prior = read_asset(prior_path, &prior_size);
    if (prior_size != 640u * 448u * 4u) unexpected_boundary("title prior frame size");
    if (!out_dir) out_dir = "../try/scratch/p73";
    if (emit && mkdir(out_dir, 0777) && errno != EEXIST) unexpected_boundary("title frame directory");
    port_gfx_set_headless(1);
    { float zscale = 16777000.0f; memcpy(flPs2State + 0x30, &zscale, 4); }
    /* flPS2InitRenderState sends TEST for ZOpe 1 before the first title draw. */
    port_gs_send_test(1);
    if (gpu && *gpu && *gpu != '0' && !port_gpu_active()) unexpected_boundary("HAL GPU unavailable");
    if (input_probe && !mlPADInitialize()) unexpected_boundary("title pad initialization");
    memset(&SystemWork, 0, sizeof SystemWork);
    memset(Psw, 0, sizeof Psw);
    if (fixture) import_fixture(fixture);
    else {
        Sys->unk_000[0] = 1;
        Sys->unk_000[1] = 5;
        Sys->unk_000[2] = 0;
        Sys->unk_030 = 0x40;
        Sys->unk_000[0x2f] = 1;
    }
    logo_init = camera_moves = work_moves = draws = copyright_calls = 0;
    fade_calls = sound_calls = overlay_calls = random_calls = 0;
    init_steps = bound_materials = 0;
    memset(menu_frame_hashes, 0, sizeof menu_frame_hashes);
    menu_init_mask = menu_load_count = menu_work_count = menu_sound_calls = 0;
    menu_work_moves = menu_draw_calls = menu_model_boundaries = 0;
    draw_menu_callback = 0;
    memset(CS_Option_Work, 0, sizeof CS_Option_Work);
    memset(CS_PadInfo, 0, sizeof CS_PadInfo);
    memset(title_handles, 0, sizeof title_handles);
    title_font_handle = 0;
    memset(screen_work, 0, sizeof screen_work);
    memset(color_ram, 0, sizeof color_ram);
    memset(work_chain_count, 0, sizeof work_chain_count);
    memset(trans_stack_count, 0, sizeof trans_stack_count);
    memset(title_objects, 0, sizeof title_objects);
    memset(title_players, 0, sizeof title_players);
    memset(&title_fog, 0, sizeof title_fog);
    memset(cam_w, 0, sizeof cam_w);
    title_sound_requests = 0;
    draw_init_calls = model_draw_calls = rendered_frames = 0;
    projected_triangles = 0;
    onscreen_triangles = 0;
    scheduled_draw = NULL;
    bg_type = bg_color = font_on = 0;
    work_free_count = 192; /* pre_title_701.ram, guest Work_free_ctr 0x3F2548 */
    hitck_free_count = 0;
    resource_hash = 0;
#ifdef PORT_TITLE_AUDIO
    audio_hash = UINT64_C(14695981039346656037);
    audio_sample_frames = 0;
    audio_nonzero = title_nonzero = pre_bgm_nonzero = 0;
    audio_frame_index = 0;
    bgm_start_frame = first_menu_se_frame = -1;
    bgm_start_count = 0;
    menu_se_requests = 0;
    se_count_base = port_snd_se_count();
    title_audio_import_options();
    port_sd_request_hook = title_audio_request;
    sdInitN();
    audio_capture = NULL;
    { const char *pcm_path = getenv("PORT_TITLE_PCM_OUT");
      if (emit && pcm_path && *pcm_path) {
          audio_capture = fopen(pcm_path, "wb");
          if (!audio_capture) unexpected_boundary("audio PCM capture open");
      }
    }
#endif
    insert_timer = 21; insert_flag = 1; queued_text_count = 0;
    for (frame = 0; frame < 60; frame++) {
        int i;
        frame_camera_calls = 0;
        queued_text_count = 0;
        memset(frame_work_calls, 0, sizeof frame_work_calls);
        memset(frame_object_calls, 0, sizeof frame_object_calls);
        /* P66: a single Start edge through the host pad decoder at frame 48.
           CS_IORead (0x13BCD0) maps flpad_root[0].trg to Psw[2]. */
        if (input_probe) {
            /* port_pad_set_keys takes raw PS2 pad bits (Start = 0x8); the decoder maps it to FLPAD_START. */
            port_pad_set_keys(0, frame == 48 ? 0x8 : 0);
            mlPADGetALL();
            Psw[2] = (u16)flpad_root[0].trg;
            Psw[12] = (u16)flpad_root[1].trg;
            if (frame == 48 && Psw[2] != FLPAD_START) unexpected_boundary("title Start edge");
        }
        flClear(0, (unsigned)bg_color);
        MainDemo();
        title_fade_move();
        if (scheduled_draw) {
            scheduled_draw();
            scheduled_draw = NULL;
        }
        if (frame < 3) memcpy(port_framebuffer(), prior, prior_size);
        else draw_title_text();
        if (frame >= 2) title_fade_draw();
        if (frame == 57) {
            const char *mixed = getenv("PORT_TITLE_MIXED_ALPHA");
            if (mixed && *mixed && *mixed != '0') {
                /* P69: controlled CPU write/readback and Ad blend over the
                   otherwise game-driven same-state title frame. */
                FLPSSprF spr = {0};
                uint32_t *fbp = port_framebuffer();
                unsigned op = flSystemRenderOperation & 0xFFu;
                int x, y;
                for (y = 100; y < 132; y++)
                    for (x = 100; x < 132; x++) fbp[y * flWidth + x] = 0xC0785028u;
                spr.x0 = 100; spr.y0 = 100; spr.x1 = 132; spr.y1 = 132;
                spr.q0 = spr.q1 = 1; spr.col = 0xFFB42814u;
                flSetRenderState(0x5D, 0x54);
                flps0D00(&spr);
                flSetRenderState(0x5D, op);
            }
        }
        { uint32_t *pixels = port_framebuffer();
          size_t count = (size_t)flWidth * (size_t)flHeight;
          uint32_t background = pixels[0];
          size_t changed = 0, p;
          char path[1024];
          if (!pixels || flWidth != 640 || flHeight != 448) unexpected_boundary("title frame dimensions");
          for (p = 0; p < count; p++) changed += (pixels[p] & 0xffffffu) != (background & 0xffffffu);
          /* P66: after Start the game fades to white (screen_fade_set(-1, 10, 1)); a frame whose fade
             has finished is fully white by design, any other uniform frame is still a hole. */
          int faded_white = input_probe && screen_work[0] && screen_work[1] == 1 && screen_work[3] == 0 &&
                            (background & 0xffffffu) == 0xffffffu;
          if (frame > 0 && !changed && !faded_white) {
              fprintf(stderr, "title_slice: projected triangles %u, onscreen %u, draw init %u, model passes %u\n",
                      projected_triangles, onscreen_triangles, draw_init_calls, model_draw_calls);
              unexpected_boundary("blank title frame");
          }
          frame_hashes[frame] = hash_state(UINT64_C(14695981039346656037), pixels, count * 4);
          if (emit) {
              snprintf(path, sizeof path, "%s/frame_%02d.png", out_dir, frame);
              if (!stbi_write_png(path, flWidth, flHeight, 4, pixels, flWidth * 4)) unexpected_boundary("title frame PNG");
              if (raw && *raw && *raw != '0') {
                  FILE *f;
                  snprintf(path, sizeof path, "%s/frame_%02d.rgba", out_dir, frame);
                  f = fopen(path, "wb");
                  if (!f || fwrite(pixels, 4, count, f) != count || fclose(f)) unexpected_boundary("title frame RGBA");
              }
          }
          if (compare_dir) {
              FILE *f;
              unsigned char *reference = malloc(count * 4);
              const unsigned char *current = (const unsigned char *)pixels;
              size_t different = 0, rgb_different = 0, alpha_only = 0, byte;
              unsigned max_delta = 0;
              if (!reference) unexpected_boundary("title frame reference allocation");
              snprintf(path, sizeof path, "%s/frame_%02d.rgba", compare_dir, frame);
              f = fopen(path, "rb");
              if (!f || fread(reference, 4, count, f) != count || fgetc(f) != EOF || fclose(f))
                  unexpected_boundary("title frame reference RGBA");
              for (p = 0; p < count; p++) {
                  int rgb_diff = memcmp(current + 4*p, reference + 4*p, 3) != 0;
                  int alpha_diff = current[4*p + 3] != reference[4*p + 3];
                  rgb_different += rgb_diff;
                  alpha_only += !rgb_diff && alpha_diff;
                  different += rgb_diff || alpha_diff;
                  for (byte = 0; byte < 4; byte++) {
                      unsigned a = current[4*p + byte], b = reference[4*p + byte];
                      unsigned delta = a > b ? a - b : b - a;
                      if (delta > max_delta) max_delta = delta;
                  }
              }
              printf("title_slice: frame %02d CPU-vs-HAL RGBA-diff=%zu RGB-diff=%zu alpha-only=%zu max-channel-delta=%u\n",
                     frame, different, rgb_different, alpha_only, max_delta);
              free(reference);
          }
          printf("title_slice: frame %02d RGBA %ux%u RGB-different=%zu hash=%016" PRIx64 "\n",
                 frame, flWidth, flHeight, changed, frame_hashes[frame]);
          rendered_frames++;
        }
        if (frame == 0) {
            if (cam_w[1] != 11100.0f || frame_camera_calls || frame_work_calls[0] || frame_work_calls[1])
                unexpected_boundary("title initialization flip");
            printf("title_slice: frame %02d: TitleLogoDispInit, screen_fade_set; work chains 0/1 ready\n", frame);
        } else if (!input_probe || frame < 48) {
            if (frame_camera_calls != 1 || frame_work_calls[0] != 1 || frame_work_calls[1] != 1)
                unexpected_boundary("per-frame camera/work calls");
            for (i = 0; i < 8; i++) if (frame_object_calls[i] != (i == 5 ? 0u : 1u))
                unexpected_boundary("per-frame dm15 object calls");
            printf("title_slice: frame %02d: TitleLogoCamMove, Work_move(0):3 dm15_00_00, Work_move(1):4 dm15_00_00; cam=(%.3f,%.3f)\n",
                   frame, cam_w[6], cam_w[1]);
        }
        h = hash_state(h, &SystemWork, sizeof SystemWork);
        h = hash_state(h, &draws, sizeof draws);
        h = hash_state(h, cam_w, sizeof cam_w);
        for (i = 0; i < 8; i++) h = hash_state(h, title_objects[i].work, sizeof title_objects[i].work);
        if (fixture) h = hash_state(h, Psw, sizeof Psw);
        title_audio_frame();
    }
#ifdef PORT_TITLE_AUDIO
    title_nonzero = audio_nonzero;
#endif
    if (input_probe) {
        if (Sys->unk_000[0] != 3 || Sys->unk_000[1] != 0 || Sys->unk_000[2] != 0 ||
            Sys->unk_030 != -0x80 || screen_work[1] != 1 || screen_work[3] != 0 ||
            rendered_frames != 60 ||
#ifndef PORT_TITLE_AUDIO
            sound_calls != 6 ||
#endif
            0)
            unexpected_boundary("title to menu transition");
        printf("title_slice: Start at frame 48 reached mode %d at frame 59, fade %d/%d, sound %u\n",
               Sys->unk_000[0], screen_work[3], screen_work[4], sound_calls);
        port_pad_set_keys(0, 0);
        { const char *menu_entry = getenv("PORT_TITLE_MENU_ENTRY_PROBE");
          if (menu_entry && *menu_entry && *menu_entry != '0') {
              /* The next scheduler tick dispatches MainMenu state 0. Keep this
                 probe bounded before state 1 allocates menu work and assets. */
              mlPADGetALL();
              Psw[2] = (u16)flpad_root[0].trg;
              Psw[12] = (u16)flpad_root[1].trg;
              if (Psw[2] || Psw[12]) unexpected_boundary("menu entry pad release");
              queued_text_count = 0;
              MainMenu();
              if (!scheduled_draw) unexpected_boundary("menu entry draw callback");
              draw_menu_callback = 1; scheduled_draw(); draw_menu_callback = 0; scheduled_draw = NULL;
              title_audio_frame();
              if (Sys->unk_000[0] != 3 || Sys->unk_000[1] != 1 ||
                  M2C_FIELD(Sys, s16 *, 0x16) != 1)
                  unexpected_boundary("matched menu entry state");
              printf("title_slice: matched MainMenu state 0 entered state %d, Sys+0x16=%d\n",
                     Sys->unk_000[1], M2C_FIELD(Sys, s16 *, 0x16));
              h = hash_state(h, &SystemWork, sizeof SystemWork);
              { const char *menu_init = getenv("PORT_TITLE_MENU_INIT_PROBE");
                if (menu_init && *menu_init && *menu_init != '0') {
                    menu_read_tables();
                    queued_text_count = 0;
                    MainMenu();
                    if (!scheduled_draw) unexpected_boundary("menu init draw callback");
                    draw_menu_callback = 1; scheduled_draw(); draw_menu_callback = 0; scheduled_draw = NULL;
                    title_audio_frame();
                    if (Sys->unk_000[1] != 2 || M2C_FIELD(Sys, s16 *, 8) != 40 ||
                        menu_init_mask != 2047u || menu_load_count != 2 || menu_work_count < 7)
                        unexpected_boundary("matched menu initializer state");
                    printf("title_slice: matched MainMenu state 1 initialized %u menu works, %u loads, fade %d\n",
                           menu_work_count, menu_load_count, M2C_FIELD(Sys, s16 *, 8));
                    h = hash_state(h, &SystemWork, sizeof SystemWork);
                    h = hash_state(h, menu_works, menu_work_count * sizeof menu_works[0]);
                    { const char *select = getenv("PORT_TITLE_MENU_SELECT_PROBE");
                      if (select && *select && *select != '0') {
                          int tick;
#ifdef PORT_TITLE_AUDIO
                          int se_before_menu = -1;
#endif
                          for (tick = 0; tick < 51; tick++) {
                              int raw = tick == 40 ? 0x20 : tick == 50 ? 0x4000 : 0;
                              port_pad_set_keys(0, raw);
                              mlPADGetALL();
                              Psw[2] = (u16)flpad_root[0].trg;
                              Psw[12] = (u16)flpad_root[1].trg;
                              queued_text_count = 0;
                              flClear(0, (unsigned)bg_color);
                              if (Sys->unk_000[1] != 2 && Sys->unk_000[1] != 3)
                                  unexpected_boundary("menu script state");
#ifdef PORT_TITLE_AUDIO
                              if (tick == 40) se_before_menu = port_snd_se_count();
#endif
                              MainMenu();
                              title_fade_move();
                              if (!scheduled_draw) unexpected_boundary("menu draw callback");
                              draw_menu_callback = 1; scheduled_draw(); draw_menu_callback = 0; scheduled_draw = NULL;
                              draw_title_text();
                              title_fade_draw();
                              menu_frame_hashes[tick] = hash_state(UINT64_C(14695981039346656037),
                                    port_framebuffer(), (size_t)flWidth * flHeight * 4);
                              if (tick == 49) {
                                  const uint32_t *px = port_framebuffer();
                                  size_t changed = 0, k;
                                  for (k = 0; k < (size_t)flWidth * flHeight; k++)
                                      changed += (px[k] & 0xffffffu) != (px[0] & 0xffffffu);
                                  if (!changed || menu_frame_hashes[41] == menu_frame_hashes[39])
                                      unexpected_boundary("visible menu text or directional frame change");
                                  printf("title_slice: menu frame 49 RGB-different=%zu hash=%016" PRIx64 "\n",
                                         changed, menu_frame_hashes[tick]);
                              }
                              h = hash_state(h, &SystemWork, sizeof SystemWork);
                              h = hash_state(h, &menu_frame_hashes[tick], sizeof menu_frame_hashes[tick]);
                              title_audio_frame();
                          }
                          port_pad_set_keys(0, 0);
                          if (Sys->unk_000[0] != 3 || Sys->unk_000[1] != 4 ||
                              Sys->unk_03B[0xB] != 1 || cursor != 1 ||
                              menu_work_count != 13 || menu_sound_calls != 3 ||
                              menu_work_moves != 106 || menu_draw_calls != 53 ||
                              menu_model_boundaries != 212)
                              unexpected_boundary("menu selected item");
                          printf("title_slice: selected menu item %d with Right then Cross; state %d, works %u, sound %u\n",
                                 Sys->unk_03B[0xB], Sys->unk_000[1], menu_work_count, menu_sound_calls);
                          printf("title_slice: bounded menu middleware: %u resource requests, %u work passes, %u model draw passes\n",
                                 menu_load_count, menu_work_moves, menu_model_boundaries);
#ifdef PORT_TITLE_AUDIO
                          if (audio_sample_frames != 113L * (PORT_SND_RATE / 60) ||
                              title_nonzero == 0 || pre_bgm_nonzero < title_nonzero ||
                              audio_nonzero <= pre_bgm_nonzero ||
                              bgm_start_frame != 101 || bgm_start_count != 1 ||
                              first_menu_se_frame != 102 || menu_se_requests < 2 ||
                              port_snd_se_count() <= se_before_menu)
                              unexpected_boundary("native title/menu audio trace");
                          printf("title_slice: audio %ld frames, nonzero=%zu hash=%016" PRIx64
                                 " title-SE=%zu pre-BGM=%zu BGM-start=%d first-menu-SE=%d SE-voices=%d\n",
                                 audio_sample_frames, audio_nonzero, audio_hash,
                                 title_nonzero, pre_bgm_nonzero, bgm_start_frame, first_menu_se_frame,
                                 port_snd_se_count() - se_count_base);
#endif
                          h = hash_state(h, menu_works, menu_work_count * sizeof menu_works[0]);
                      }
                    }
                }
              }
          }
        }
        goto finish;
    }
    if (Sys->unk_000[1] != 5 || Sys->unk_000[2] != 1 ||
        logo_init != 1 || fade_calls != 1 ||
        camera_moves != 59 || work_moves != 118 || draws != 59 ||
        copyright_calls != 59 || overlay_calls != 180 || random_calls != 60 || title_sound_requests != 2 ||
#ifndef PORT_TITLE_AUDIO
        sound_calls != 3 ||
#endif
        rendered_frames != 60 || draw_init_calls != 59 || model_draw_calls != 295) {
        fprintf(stderr, "title_slice: boundary/state mismatch: state=%d,%d logo=%u camera=%u work=%u draws=%u\n",
                Sys->unk_000[1], Sys->unk_000[2], logo_init, camera_moves, work_moves, draws);
        exit(2);
    }
    if (init_steps != 511 || !resource_hash || bg_type != 1 ||
        screen_work[0] != 0 || screen_work[3] != 0 || screen_work[4] != 40 ||
        Sys->unk_000[0x2f] != 1 || !title_font_handle ||
        title_fog.enabled || title_fog.index != -1 ||
        work_free_count != 184 || hitck_free_count != 32 ||
        work_chain_count[0] + work_chain_count[1] != 7 ||
        title_players[0].opponent != 1 || title_players[1].opponent != 0 ||
        title_players[1].disp_prio != 8 ||
        fabsf(cam_w[6] - 35.4f) > 0.001f ||
        work_s16(title_objects[0].work, 0x1c) != 58 ||
        work_s16(title_objects[2].work, 0x1c) != 58 ||
        title_objects[6].work[5] != 1 ||
        work_s16(title_objects[6].work, 0x1c) != 38 ||
        work_float(title_objects[0].work, 0x68) >= 1.0f)
        unexpected_boundary("initializer state");
finish:
#ifdef PORT_TITLE_AUDIO
    if (audio_capture && fclose(audio_capture)) unexpected_boundary("audio PCM capture close");
    audio_capture = NULL;
    port_sd_request_hook = NULL;
#endif
    resource_hash = hash_state(resource_hash, screen_work, sizeof screen_work);
    resource_hash = hash_state(resource_hash, &bg_type, sizeof bg_type);
    resource_hash = hash_state(resource_hash, &bg_color, sizeof bg_color);
    resource_hash = hash_state(resource_hash, color_ram, sizeof color_ram);
    resource_hash = hash_state(resource_hash, work_chain_count, sizeof work_chain_count);
    resource_hash = hash_state(resource_hash, trans_stack_count, sizeof trans_stack_count);
    resource_hash = hash_state(resource_hash, hitck_state, sizeof hitck_state);
    resource_hash = hash_state(resource_hash, player_state, sizeof player_state);
    resource_hash = hash_state(resource_hash, title_players, sizeof title_players);
    resource_hash = hash_state(resource_hash, &work_free_count, sizeof work_free_count);
    resource_hash = hash_state(resource_hash, &hitck_free_count, sizeof hitck_free_count);
    resource_hash = hash_state(resource_hash, title_objects, sizeof title_objects);
    resource_hash = hash_state(resource_hash, &title_fog, sizeof title_fog);
    resource_hash = hash_state(resource_hash, cam_w, sizeof cam_w);
    resource_hash = hash_state(resource_hash, &font_on, sizeof font_on);
    resource_hash = hash_state(resource_hash, prior, prior_size);
    printf("title_slice: final native state hash %016" PRIx64 "\n", resource_hash);
    free(prior);
    printf("title_slice: reached boundaries: fade=%u sound=%u title_sound=%u copyright=%u overlay=%u random=%u; fade/legal/insert rendered\n",
           fade_calls, sound_calls, title_sound_requests,
           copyright_calls, overlay_calls, random_calls);
    printf("title_slice: %s draw: %u callbacks, %u initializers, %u model passes, %u projected triangles, %u onscreen triangles\n",
           gpu && *gpu && *gpu != '0' ? "HAL" : "CPU",
           draws, draw_init_calls, model_draw_calls, projected_triangles, onscreen_triangles);
    port_free_pmd(&title_model);
    free(title_color_bytes);
    title_color_bytes = NULL;
    port_release_ptx(title_handles, 12);
    port_release_ptx(&title_font_handle, 1);
    return h;
}

int main(int argc, char **argv) {
    TitleFixture fixture;
    const TitleFixture *entry = NULL;
    uint64_t first, second;
    uint64_t first_frames[60];
    uint64_t first_menu_frames[51];
#ifdef PORT_TITLE_AUDIO
    uint64_t first_audio_hash;
    size_t first_audio_nonzero, first_title_nonzero, first_pre_bgm_nonzero;
    long first_audio_frames;
    int first_bgm_frame, first_bgm_count, first_se_frame, first_se_requests, first_se_voices;
#endif
    if (argc > 2) { fputs("usage: title_slice [P70 capture]\n", stderr); return 2; }
    if (argc == 2) {
        load_fixture(argv[1], &fixture);
        entry = &fixture;
        printf("title_slice: imported flip %" PRIu64 " guest fields Sys[0..9], Sys[0x26], Sys[0x30], Sys[0x46], Sys[0x58], Sys[0x5a], Psw[2], Psw[12]\n", fixture.flip);
    }
    first = run(entry, 1);
    memcpy(first_frames, frame_hashes, sizeof first_frames);
    memcpy(first_menu_frames, menu_frame_hashes, sizeof first_menu_frames);
#ifdef PORT_TITLE_AUDIO
    first_audio_hash = audio_hash;
    first_audio_nonzero = audio_nonzero;
    first_title_nonzero = title_nonzero;
    first_pre_bgm_nonzero = pre_bgm_nonzero;
    first_audio_frames = audio_sample_frames;
    first_bgm_frame = bgm_start_frame;
    first_bgm_count = bgm_start_count;
    first_se_frame = first_menu_se_frame;
    first_se_requests = menu_se_requests;
    first_se_voices = port_snd_se_count() - se_count_base;
#endif
    { uint64_t first_resources = resource_hash;
      second = run(entry, 0);
      if (first_resources != resource_hash) { fputs("title_slice: nondeterministic native state hash\n", stderr); return 2; }
    }
    if (memcmp(first_frames, frame_hashes, sizeof first_frames)) { fputs("title_slice: nondeterministic frame hashes\n", stderr); return 2; }
    if (memcmp(first_menu_frames, menu_frame_hashes, sizeof first_menu_frames)) { fputs("title_slice: nondeterministic menu frame hashes\n", stderr); return 2; }
    if (first != second) { fputs("title_slice: nondeterministic state hash\n", stderr); return 2; }
#ifdef PORT_TITLE_AUDIO
    if (first_audio_hash != audio_hash || first_audio_nonzero != audio_nonzero ||
        first_title_nonzero != title_nonzero || first_pre_bgm_nonzero != pre_bgm_nonzero ||
        first_audio_frames != audio_sample_frames || first_bgm_frame != bgm_start_frame ||
        first_bgm_count != bgm_start_count ||
        first_se_frame != first_menu_se_frame || first_se_requests != menu_se_requests ||
        first_se_voices != port_snd_se_count() - se_count_base) {
        fputs("title_slice: nondeterministic audio trace\n", stderr);
        return 2;
    }
#endif
    { const char *select = getenv("PORT_TITLE_MENU_SELECT_PROBE");
      if (select && *select && *select != '0')
          printf("title_slice: 51 menu frames, frame-hash series %016" PRIx64 "\n",
                 hash_state(UINT64_C(14695981039346656037), menu_frame_hashes, sizeof menu_frame_hashes));
    }
    printf("title_slice: 60 matched title updates, state hash %016" PRIx64
           ", logo init 1, camera 59, work 118, draw callbacks 59\n", first);
    return 0;
}
