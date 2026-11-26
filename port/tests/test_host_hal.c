/* Tests for Platform/Renderer HAL (port_hal.h) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "port_hal.h"
#include "port_gfx.h"

static int fails = 0;
#define CHECK(c) do { if (!(c)) { fprintf(stderr, "%s:%d: CHECK(%s) failed\n", __FILE__, __LINE__, #c); fails++; } } while (0)

static int custom_init_called = 0;
static int custom_clear_called = 0;
static int custom_flip_called = 0;

static bool mock_init(const PortGfxConfig *cfg) {
    (void)cfg;
    custom_init_called++;
    return true;
}

static void mock_clear(int mode, uint32_t argb) {
    (void)mode; (void)argb;
    custom_clear_called++;
}

static void mock_flip(int mode) {
    (void)mode;
    custom_flip_called++;
}

static PortHalRenderer mock_renderer = {
    "mock_backend",
    PORT_BACKEND_HEADLESS,
    mock_init,
    NULL,
    NULL,
    NULL,
    mock_clear,
    mock_flip,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL
};

static void test_default_hal(void) {
    PortGfxConfig cfg = {
        "CVS2 Test",
        640,
        448,
        1.0f,
        true,
        true, /* headless */
        false,
        PORT_BACKEND_SOFTWARE
    };

    CHECK(port_hal_init(&cfg) == true);
    const PortHalRenderer *hal = port_hal_get_renderer();
    CHECK(hal != NULL);
    CHECK(strcmp(hal->backend_name, "software_default") == 0);
    CHECK(hal->get_render_scale() == 1.0f);

    hal->set_render_scale(2.0f);
    CHECK(hal->get_render_scale() == 2.0f);

    /* Frame clear test via HAL */
    hal->clear(0, 0xFF112233);
    uint32_t *fb = hal->get_framebuffer();
    CHECK(fb != NULL);

    port_hal_shutdown();
}

static void test_custom_backend_switch(void) {
    custom_init_called = 0;
    custom_clear_called = 0;
    custom_flip_called = 0;

    CHECK(port_hal_set_renderer(&mock_renderer) == true);
    const PortHalRenderer *hal = port_hal_get_renderer();
    CHECK(strcmp(hal->backend_name, "mock_backend") == 0);

    PortGfxConfig cfg = { "Mock", 640, 480, 1.0f, false, true, false, PORT_BACKEND_HEADLESS };
    port_hal_init(&cfg);
    CHECK(custom_init_called == 1);

    hal->clear(0, 0);
    CHECK(custom_clear_called == 1);

    hal->flip(0);
    CHECK(custom_flip_called == 1);

    /* Revert to default */
    port_hal_set_renderer(NULL);
    hal = port_hal_get_renderer();
    CHECK(strcmp(hal->backend_name, "software_default") == 0);
}

/* P104: port_hal_submit splits TEST.AFAIL FB_ONLY / ZB_ONLY / RGB_ONLY into the passing draw and the inverted alpha
 * test writing only what AFAIL allows (host_hal_batch.c). A recording backend checks the draws it receives. */
#define REC_MAX 8
static PortHalBatch rec[REC_MAX];
static int nrec;
static void rec_draw(const PortHalBatch *b) { if (nrec < REC_MAX) rec[nrec] = *b; nrec++; }
static const PortHalGpu rec_gpu = { "rec", NULL, NULL, NULL, NULL, NULL, NULL, NULL, rec_draw, NULL };

static int split(uint8_t atst, uint8_t afail, uint8_t zwrite, uint32_t mask) {
    PortHalState st;
    memset(&st, 0, sizeof st);
    st.atst = atst; st.aref = 0x40; st.afail = afail; st.zwrite = zwrite; st.colour_mask = mask;
    st.blend = 1; st.ztst = PORT_HAL_Z_GEQUAL;
    PortHalVertex v[2];
    memset(v, 0, sizeof v);
    nrec = 0;
    port_hal_submit_begin(&rec_gpu);
    port_hal_submit(PORT_HAL_SPRITES, &st, v, 2);
    CHECK(port_hal_submit_end() == (uint32_t)nrec);
    for (int i = 0; i < nrec && i < REC_MAX; i++) CHECK(rec[i].count == 2 && (nrec == 1 || rec[i].state.afail == 0) && rec[i].state.aref == 0x40);  /* a passing-only draw goes unchanged */
    return nrec;
}

static void test_afail_split(void) {
    /* KEEP, or a test that always passes: one unchanged draw */
    CHECK(split(PORT_HAL_ATST_GEQUAL, 0, 1, 0) == 1 && rec[0].state.atst == PORT_HAL_ATST_GEQUAL && rec[0].state.zwrite == 1);
    CHECK(split(PORT_HAL_ATST_ALWAYS, 2, 1, 0) == 1 && rec[0].state.atst == PORT_HAL_ATST_ALWAYS);
    /* FB_ONLY: passing pixels as drawn, failing pixels colour only (no Z) */
    CHECK(split(PORT_HAL_ATST_GEQUAL, 1, 1, 0) == 2);
    CHECK(rec[0].state.atst == PORT_HAL_ATST_GEQUAL && rec[0].state.zwrite == 1 && rec[0].state.colour_mask == 0 && rec[0].state.blend == 1);
    CHECK(rec[1].state.atst == PORT_HAL_ATST_LESS && rec[1].state.zwrite == 0 && rec[1].state.colour_mask == 0 && rec[1].state.blend == 1);
    /* ZB_ONLY: failing pixels write Z only (no colour, no blend); with NEVER only that pass is drawn (the game's Z reset) */
    CHECK(split(PORT_HAL_ATST_NEVER, 2, 1, 0x00FF00FFu) == 1);
    CHECK(rec[0].state.atst == PORT_HAL_ATST_ALWAYS && rec[0].state.zwrite == 1 && rec[0].state.colour_mask == 0xFFFFFFFFu && rec[0].state.blend == 0);
    CHECK(split(PORT_HAL_ATST_GREATER, 2, 1, 0) == 2 && rec[1].state.atst == PORT_HAL_ATST_LEQUAL && rec[1].state.colour_mask == 0xFFFFFFFFu);
    /* ZB_ONLY with Z writes off writes nothing on failing pixels: no second pass */
    CHECK(split(PORT_HAL_ATST_GEQUAL, 2, 0, 0) == 1 && rec[0].state.atst == PORT_HAL_ATST_GEQUAL);
    /* RGB_ONLY: failing pixels keep alpha and Z */
    CHECK(split(PORT_HAL_ATST_EQUAL, 3, 1, 0x0000FF00u) == 2);
    CHECK(rec[1].state.atst == PORT_HAL_ATST_NOTEQUAL && rec[1].state.zwrite == 0 && rec[1].state.colour_mask == 0xFF00FF00u);
    /* every test inverts to its complement */
    static const uint8_t inv[8][2] = { { PORT_HAL_ATST_LESS, PORT_HAL_ATST_GEQUAL }, { PORT_HAL_ATST_LEQUAL, PORT_HAL_ATST_GREATER },
                                       { PORT_HAL_ATST_EQUAL, PORT_HAL_ATST_NOTEQUAL }, { PORT_HAL_ATST_GEQUAL, PORT_HAL_ATST_LESS },
                                       { PORT_HAL_ATST_GREATER, PORT_HAL_ATST_LEQUAL }, { PORT_HAL_ATST_NOTEQUAL, PORT_HAL_ATST_EQUAL } };
    for (int i = 0; i < 6; i++) CHECK(split(inv[i][0], 1, 1, 0) == 2 && rec[1].state.atst == inv[i][1]);
    /* the two passes differ in state, so consecutive split draws do not merge across them */
    PortHalState st;
    memset(&st, 0, sizeof st);
    st.atst = PORT_HAL_ATST_GEQUAL; st.afail = 1; st.zwrite = 1;
    PortHalVertex v[4];
    memset(v, 0, sizeof v);
    nrec = 0;
    port_hal_submit_begin(&rec_gpu);
    port_hal_submit(PORT_HAL_SPRITES, &st, v, 2);
    port_hal_submit(PORT_HAL_SPRITES, &st, v + 2, 2);
    CHECK(port_hal_submit_end() == 4 && nrec == 4);
    CHECK(rec[0].state.atst == PORT_HAL_ATST_GEQUAL && rec[1].state.atst == PORT_HAL_ATST_LESS && rec[2].state.atst == PORT_HAL_ATST_GEQUAL);
}

/* P104: GS CLAMP decodes to the sampler approximation and the exact wrap fields (the fighters' REGION_CLAMP tiles) */
static void test_decode_clamp(void) {
    PortHalState st;
    memset(&st, 0, sizeof st);
    port_hal_decode_clamp(0xfc301bc60aull, &st);   /* draw 1770 of the P68 fight at flip 2500 */
    CHECK(st.clamp_u == 1 && st.clamp_v == 1 && st.wrap_u == 2 && st.wrap_v == 2);
    CHECK(st.umin == 0x060 && st.umax == 0x06F && st.vmin == 0x030 && st.vmax == 0x03F);
    port_hal_decode_clamp(0x7ull | (5ull << 4) | (9ull << 14), &st);   /* WMS region repeat, WMT clamp */
    CHECK(st.wrap_u == 3 && st.wrap_v == 1 && st.umin == 5 && st.umax == 9 && st.clamp_u == 1);
}

int main(void) {
    flInitialize();
    test_decode_clamp();
    test_default_hal();
    test_custom_backend_switch();
    test_afail_split();

    if (fails == 0) {
        printf("test_host_hal: OK\n");
        return 0;
    } else {
        fprintf(stderr, "test_host_hal: %d failure(s)\n", fails);
        return 1;
    }
}
