#ifndef PSP_MEMPROFILE_H
#define PSP_MEMPROFILE_H

typedef struct {
    const char *name;
    unsigned flfms_bytes;
    unsigned tmpbuff_bytes;
} PspMemProfile;

unsigned psp_largest_malloc_kb(void);
const PspMemProfile *psp_mem_profile(void);
unsigned psp_boot_largest_kb(void);

#endif
