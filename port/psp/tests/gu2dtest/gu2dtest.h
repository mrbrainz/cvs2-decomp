/* Shared o32 <-> EABI32 interface for cvs2_gu2dtest (P18). */
#ifndef GU2DTEST_H
#define GU2DTEST_H

void gt_log(const char *s);
void gt_report(const char *name, int pass, const char *detail);
int  run_gu2d_tests(void);

#endif /* GU2DTEST_H */
