#ifndef CLAYTEST_H
#define CLAYTEST_H

typedef struct {
    const char *name;
    int pass;
    const char *fmt;
    unsigned a, b, c, d;
} CtReportArgs;

void ct_log(const char *s);
void ct_report(const char *name, int pass, const char *detail);
void ct_report_fmt(const CtReportArgs *r);
int  run_clay_tests(void);

#endif /* CLAYTEST_H */
