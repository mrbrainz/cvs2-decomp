// P130/P151: the guest environment is the PORT_* host variables and nothing else, and argv[0] is fixed, so that
// guest memory does not depend on the host; tools/wasm_host.c (the native build) does the same.
Module.thisProgram = './this.program';
// The glue mirrors process.env itself, so that object is replaced (deleting keys would also change node's own
// time zone).
Module.preRun = [() => {
    process.env = Object.fromEntries(Object.entries(process.env).filter(([k]) => k.startsWith("PORT_")));
}];
// PORT_BOOT_MEMDUMP: the whole linear memory at exit, to compare with the native build
Module.onExit = () => {
    if (process.env.PORT_BOOT_MEMDUMP) require("node:fs").writeFileSync(process.env.PORT_BOOT_MEMDUMP, HEAPU8);
};
