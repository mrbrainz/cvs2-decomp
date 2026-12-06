#ifndef PSP_MEM_H
#define PSP_MEM_H

void psp_mem_sample_free(void);
void psp_mem_hwm_report(const char *when, int scan_pages);
unsigned psp_mem_oom_total(void);
unsigned psp_mem_min_free_kb(void);

#endif
