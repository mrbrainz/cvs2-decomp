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

int main(void) {
    flInitialize();
    test_default_hal();
    test_custom_backend_switch();

    if (fails == 0) {
        printf("test_host_hal: OK\n");
        return 0;
    } else {
        fprintf(stderr, "test_host_hal: %d failure(s)\n", fails);
        return 1;
    }
}
