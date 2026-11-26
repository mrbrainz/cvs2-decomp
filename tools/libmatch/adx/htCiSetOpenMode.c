typedef int s32;

extern s32 htg_ci_open_mode;

void htCiSetOpenMode(s32 arg0) {
    if (arg0 != 0) {
        if (arg0 == 1) {
            htg_ci_open_mode = arg0;
            return;
        }
        /* Duplicate return node #4. Try simplifying control flow for better match */
        htg_ci_open_mode = 0x8001;
        return;
    }
    htg_ci_open_mode = 0x8001;
}
