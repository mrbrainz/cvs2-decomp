typedef unsigned int size_t;

void *memset(void *s, int c, size_t n);

void ADXSTMF_Destroy(void *stmf) {
    memset(stmf, 0, 0x40);
}
