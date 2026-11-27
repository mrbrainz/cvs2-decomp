/* P156: newlib's errno accessor for the libm of tools/wasm_libm.sh (wf_pow.c, wf_sqrt.c set errno). */
int *__errno(void) {
    static int value;
    return &value;
}
