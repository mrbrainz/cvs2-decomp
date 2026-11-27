// P153: the wasm module's sleep (include/port_os.h): block the thread, without polling the clock. The native
// host provides the same import in tools/wasm_host.c.
addToLibrary({
    port_host_sleep: (ms) => {
        if (ms > 0) Atomics.wait(new Int32Array(new SharedArrayBuffer(4)), 0, 0, ms);
    },
});
