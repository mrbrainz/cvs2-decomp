// P130: pass PORT_* host environment variables into the wasm program.
Module.preRun = [() => { for (const [k, v] of Object.entries(process.env)) if (k.startsWith("PORT_")) ENV[k] = v; }];
