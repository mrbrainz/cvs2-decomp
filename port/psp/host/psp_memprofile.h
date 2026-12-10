#ifndef PSP_MEMPROFILE_H
#define PSP_MEMPROFILE_H

typedef struct {
    const char *name;
    unsigned flfms_bytes;
    unsigned tmpbuff_bytes;
    int psp1000;          /* P234: the PSP-1000 profile (24 MB user RAM), auto or PSP_PROFILE=1000 */
    unsigned cap_kb;      /* PSP_HEAP_CAP_KB: heap held down to this on a bigger PSP (0 = none) */
} PspMemProfile;

unsigned psp_largest_malloc_kb(void);
const PspMemProfile *psp_mem_profile(void);
unsigned psp_boot_largest_kb(void);

#endif
