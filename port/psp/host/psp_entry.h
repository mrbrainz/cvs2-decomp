/* Calls between the EABI32 module entry (psp_entry.c, psp-gcc) and the o32
 * host/game (clang). Each takes <= 4 int/pointer args (see abi_test). */
#ifndef PSP_ENTRY_H
#define PSP_ENTRY_H
#include <stdio.h>
#include <sys/types.h>

void psp_log(const char *s);
void psp_log_start(int on);   /* 1 = write cvs2_psp.log, from the first line; 0 = no file, old ones go */
const char *psp_game_dir(void);
void psp_mem_report(const char *when);
void psp_prx_image_report(void);
int psp_mkdir_shim(const char *path);

struct psp_fseeko_args { FILE *f; off_t off; int whence; };
int psp_fseeko_shim(const struct psp_fseeko_args *a);

struct psp_lseek_args { int fd; off_t off; int whence; };
off_t psp_lseek_shim(const struct psp_lseek_args *a);

struct psp_read_args { const char *path; unsigned offset; void *buf; unsigned size; };
int psp_read_file_range(const struct psp_read_args *a);

extern const char *psp_eboot_path;
int cvs2_psp_run(void);
#endif
