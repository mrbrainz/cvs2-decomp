/* POSIX calls the host tests use, mapped for Windows (MinGW). Include after the system headers.
 * Kept in port/tests so port/include (and with it the recomp build) is untouched. */
#ifndef PORT_TEST_COMPAT_H
#define PORT_TEST_COMPAT_H
#ifdef _WIN32
#include <direct.h>
#include <io.h>
#include <stdlib.h>
#include <string.h>
#define setenv(k, v, o) _putenv_s((k), (v))
#define mkdir(p, m) _mkdir(p)
static inline char *port_test_mkdtemp(char *tmpl) {
    /* "/tmp/..." has no Windows meaning: make the directory under the working directory instead */
    if (strncmp(tmpl, "/tmp/", 5) == 0) memmove(tmpl, tmpl + 5, strlen(tmpl + 5) + 1);
    if (_mktemp_s(tmpl, strlen(tmpl) + 1) != 0 || _mkdir(tmpl) != 0) return NULL;
    return tmpl;
}
#define mkdtemp(t) port_test_mkdtemp(t)
#endif
#endif
