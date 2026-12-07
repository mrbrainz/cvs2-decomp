/* Force-included into the PSP shims (tools/psp_build.py). They build with
 * -fno-builtin, which turns a 4-byte memcpy or an fabsf into a call; the
 * renderer and the sprite cache do thousands of those a frame (P180). */
#ifndef PSP_FAST_MEM_H
#define PSP_FAST_MEM_H
#include <math.h>
#include <string.h>
#define memcpy(...) __builtin_memcpy(__VA_ARGS__)
#define memset(...) __builtin_memset(__VA_ARGS__)
#define memcmp(...) __builtin_memcmp(__VA_ARGS__)
#define fabsf(x)    __builtin_fabsf(x)
#endif
