/* scevu0applymatrix/sceVu0CameraMatrix ee-gcc2.9-991111 -O2 -G0 */
typedef float FMATRIX[4][4] __attribute__((aligned(16)));
void sceVu0UnitMatrix(FMATRIX);
void sceVu0OuterProduct(float *, float *, float *);
void sceVu0Normalize(float *, float *);
void sceVu0TransMatrix(FMATRIX, FMATRIX, float *);
int sceVu0InversMatrix(FMATRIX, FMATRIX);

void sceVu0CameraMatrix(FMATRIX m, float *p, float *zd, float *yd) {
    FMATRIX w;
    float xd[4] __attribute__((aligned(16)));

    sceVu0UnitMatrix(w);
    sceVu0OuterProduct(xd, yd, zd);
    sceVu0Normalize(w[0], xd);
    sceVu0Normalize(w[2], zd);
    sceVu0OuterProduct(w[1], w[2], w[0]);
    sceVu0TransMatrix(w, w, p);
    sceVu0InversMatrix(m, w);
}
