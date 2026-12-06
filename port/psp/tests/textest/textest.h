/* Shared o32 <-> EABI32 interface for cvs2_textest (P19). */
#ifndef TEXTEST_H
#define TEXTEST_H

void tt_log(const char *s);
void tt_report(const char *name, int pass, const char *detail);
int  run_tex_tests(void);

#endif /* TEXTEST_H */
