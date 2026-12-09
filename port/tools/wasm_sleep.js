// P153: the wasm module's sleep (include/port_os.h): block the thread, without polling the clock. The native
// host provides the same import in tools/wasm_host.c.
addToLibrary({
    // P165: the renderer HAL imports (shims/host_gpu_import.c). node has no GPU: create fails, so the module keeps
    // its CPU path; the native host serves them in tools/wasm_host_hal.c.
    port_hal_host_create: (w, h, scale, scaleY, headless) => 0,
    port_hal_host_destroy: () => {},
    port_hal_host_texture_create: (w, h, rgba) => 0,
    port_hal_host_texture_update: (handle, rgba) => {},
    port_hal_host_texture_destroy: (handle) => {},
    port_hal_host_texture_source: (handle, pix, stride, psm, rx, ry, rw, rh, clut, cpsm) => {},
    port_hal_host_begin_frame: (clear, rgba) => {},
    port_hal_host_draw: (prim, st, v, count) => {},
    port_hal_host_video: (op, value) => 0x01000001,
    port_hal_host_end_frame: (out, w, h) => {},
    // P155: the audio import (shims/host_snd.c port_snd_pump): node plays nothing; -1 = no device, no pacing.
    port_snd_host_push: (pcm, frames) => -1,
    // P190: the pad import (shims/host_pad.c port_pad_poll): node has no live input; -1 keeps the scripted pads.
    port_pad_host_read: (out) => -1,
    port_pad_host_rumble: (port, small, large) => {},   // P230: no motors in node
    // P160: the frame import (port/tools/boot_slice.c): the native host's freeze watchdog and reports; node: none.
    port_host_frame: (frame) => {},
    port_host_present: (rgba, w, h) => {},   // P208
    port_host_sleep: (ms) => {
        if (ms > 0) Atomics.wait(new Int32Array(new SharedArrayBuffer(4)), 0, 0, ms);
    },
});
