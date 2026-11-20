/* shim for building gcc-2.95.2 libgcc2.c standalone with ee-gcc (EE: little-endian, 64-bit regs) */
#define BITS_PER_UNIT 8
#define WORDS_BIG_ENDIAN 0
#define LONG_DOUBLE_TYPE_SIZE 64
#define inhibit_libc
#define SUPPORTS_WEAK 0
