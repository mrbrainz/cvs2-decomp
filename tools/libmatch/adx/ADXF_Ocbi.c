/* adxf_2EE458/ADXF_Ocbi — ee-gcc2.9-991111 -O2 -G0 */
void InvalidDCache(void *first, void *last);

void ADXF_Ocbi(void *buf, long size) {
    InvalidDCache(buf, (char *)buf + size - 1);
}
