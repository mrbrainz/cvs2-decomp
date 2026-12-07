/* P103: the system calls of the native host (wasm_host*.c). macOS and Linux have them; on Windows wasm_host_win.c
   supplies the same names over Win32 and the UCRT, for clang with the MSVC libraries and for MinGW alike. Include it
   after the project headers and instead of the POSIX ones. */
#ifndef WASM_HOST_OS_H
#define WASM_HOST_OS_H
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#ifdef _WIN32
#include "wasm_host_win.h"
#else
#include <dirent.h>
#include <pthread.h>
#include <unistd.h>
extern char **environ;
#endif
#endif
