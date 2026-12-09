/* scevu0applymatrix/sceVu0LightColorMatrix ee-gcc2.9-991111 -O2 -G0 */
void sceVu0CopyVector(float *, float *);

void sceVu0LightColorMatrix(float m[4][4], float c0[4], float c1[4], float c2[4], float a[4]) {
    sceVu0CopyVector(m[0], c0);
    sceVu0CopyVector(m[1], c1);
    sceVu0CopyVector(m[2], c2);
    sceVu0CopyVector(m[3], a);
}
