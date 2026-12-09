/* scevu0applymatrix/sceVu0NormalLightMatrix ee-gcc2.9-991111 -O2 -G0 */
void sceVu0ScaleVector(float *, float *, float);
void sceVu0Normalize(float *, float *);
void sceVu0TransposeMatrix(float (*)[4], float (*)[4]);

void sceVu0NormalLightMatrix(float m[4][4], float *l0, float *l1, float *l2) {
    float t[4] __attribute__((aligned(16)));

    sceVu0ScaleVector(t, l0, -1.0f);
    sceVu0Normalize(m[0], t);
    sceVu0ScaleVector(t, l1, -1.0f);
    sceVu0Normalize(m[1], t);
    sceVu0ScaleVector(t, l2, -1.0f);
    sceVu0Normalize(m[2], t);
    m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[3][3] = 1.0f;
    sceVu0TransposeMatrix(m, m);
}
