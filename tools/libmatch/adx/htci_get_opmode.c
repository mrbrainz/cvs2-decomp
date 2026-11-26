typedef int s32;

extern s32 htg_ci_open_mode;

s32 htci_get_opmode(void) {
    return htg_ci_open_mode;
}
