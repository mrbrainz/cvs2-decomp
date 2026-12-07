/* Debug (CVS2_PSP_CRUMBS): called by the psp_crumbs.sx trampolines. */
#include <stdio.h>

__attribute__((weak)) void psp_log(const char *s) { (void)s; }

void psp_crumb(const char *name)
{
    char line[96];
    snprintf(line, sizeof line, "[crumb] %s\n", name ? name : "(null)");
    fputs(line, stderr);
    psp_log(line);
}
