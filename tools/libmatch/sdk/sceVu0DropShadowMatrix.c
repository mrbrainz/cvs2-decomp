/* scevu0applymatrix/sceVu0DropShadowMatrix ee-gcc2.9-991111-01 -O2 -G0 -Wa,-mips4 */
typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));
void sceVu0DropShadowMatrix(sceVu0FMATRIX m, sceVu0FVECTOR lp, float a, float b, float c, int mode)
{
    if (mode) {
        float x = lp[0], y = lp[1], z = lp[2];
        float d = (float)1 - (a * x + b * y + c * z);

        m[0][0] = a * x + d, m[1][0] = b * x, m[2][0] = c * x, m[3][0] = -x;
        m[0][1] = a * y, m[1][1] = b * y + d, m[2][1] = c * y, m[3][1] = -y;
        m[0][2] = a * z, m[1][2] = b * z, m[2][2] = c * z + d, m[3][2] = -z;
        m[0][3] = a, m[1][3] = b, m[2][3] = c, m[3][3] = d - (float)1;
    } else {
        float p = lp[0], q = lp[1], r = lp[2];
        float n = a * p + b * q + c * r;
        float nr = -(float)1.0 / n;

        m[0][0] = nr * (a * p - n), m[1][0] = nr * (b * p), m[2][0] = nr * (c * p), m[3][0] = nr * (-p);
        m[0][1] = nr * (a * q), m[1][1] = nr * (b * q - n), m[2][1] = nr * (c * q), m[3][1] = nr * (-q);
        m[0][2] = nr * (a * r), m[1][2] = nr * (b * r), m[2][2] = nr * (c * r - n), m[3][2] = nr * (-r);
        m[0][3] = 0.0f, m[1][3] = 0.0f, m[2][3] = 0.0f, m[3][3] = nr * (-n);
    }
}
