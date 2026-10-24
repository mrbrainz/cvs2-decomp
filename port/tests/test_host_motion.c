/* Host tests for the flib hierarchy / init-motion-set shims (shims/host_motion.c). Synthetic sets only. */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "port_motion.h"

typedef float FMATRIX[4][4];
int flCreateInitMotionSetHandle(FLMotionDesc *desc);
int flReleaseInitMotionSetHandle(int h);
int flGetHierarchyNum(int h);
int flGetHierarchy(FLHierNode *nodes, int h);
void *flPS2GetSystemBuffAdrs(int h);
void flmatMul(FMATRIX d, FMATRIX a, FMATRIX b);
void flmatInit(FMATRIX m);
void flmatRotXYZ33(FMATRIX m, float x, float y, float z);

static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)
static int near(float a, float b) { return fabsf(a - b) < 1e-4f; }
static int is_ident(FMATRIX m) {
    int i, j;
    for (i = 0; i < 4; i++) for (j = 0; j < 4; j++) if (!near(m[i][j], i == j)) return 0;
    return 1;
}
static int mat_eq(FMATRIX a, FMATRIX b) {
    int i, j;
    for (i = 0; i < 4; i++) for (j = 0; j < 4; j++) if (!near(a[i][j], b[i][j])) return 0;
    return 1;
}

static struct { FLMotionSet h; FLMotionRec r[3]; } set;

static void rec(int i, int child, int sib, float rx, float ry, float rz, float tx, float ty, float tz) {
    FLMotionRec *r = &set.r[i];
    r->id = (int16_t)(10 + i); r->attr = 0x8001; r->unk_06 = (int16_t)child; r->unk_08 = (int16_t)sib;
    r->unk_0A = (int16_t)(20 + i);
    r->scale[0] = r->scale[1] = r->scale[2] = 1.0f + i;
    r->rot[0] = rx; r->rot[1] = ry; r->rot[2] = rz;
    r->trans[0] = tx; r->trans[1] = ty; r->trans[2] = tz;
}

static void test_invert(void) {
    FMATRIX m, inv, p; int i, j;
    flmatInit(m);
    flmatRotXYZ33(m, 0.3f, -1.1f, 2.0f);
    for (i = 0; i < 3; i++) for (j = 0; j < 3; j++) m[i][j] *= (float)(i + 2); /* row scales 2, 3, 4 */
    m[3][0] = 5; m[3][1] = -7; m[3][2] = 11;
    plmatInvert(inv, m);
    flmatMul(p, m, inv); CHECK(is_ident(p));
    flmatMul(p, inv, m); CHECK(is_ident(p));
}

static void test_hierarchy(void) {
    FLMotionDesc desc; FLHierNode nodes[3]; FMATRIX p, l0, l1, l2, w0;
    int h, i;
    memset(&set, 0, sizeof set);
    set.h.count = 3; set.h.size = sizeof set;
    rec(0, 1, -1, 0.1f, 0.2f, 0.3f, 1, 2, 3); /* root, child 1 */
    rec(1, -1, 2, 0.5f, 0, 0, 0, 10, 0);      /* child of 0, sibling 2 */
    rec(2, -1, -1, 0, 0.7f, 0, 4, 0, 0);      /* child of 0 via sibling chain */
    memset(&desc, 0, sizeof desc); desc.data = &set.h;
    h = flCreateInitMotionSetHandle(&desc);
    CHECK(h > 0);
    CHECK(flPS2GetSystemBuffAdrs(h) != &set.h && !memcmp(flPS2GetSystemBuffAdrs(h), &set, sizeof set));
    set.h.count = 99; /* the handle owns a copy */
    CHECK(flGetHierarchyNum(h) == 3);
    memset(nodes, 0xCD, sizeof nodes);
    CHECK(flGetHierarchy(nodes, h) == 1);
    for (i = 0; i < 3; i++) {
        CHECK(nodes[i].count == 3 && nodes[i].id == 10 + i && nodes[i].unk_18 == 20 + i && nodes[i].attr == 0x8001);
        CHECK(nodes[i].unk_1C == 0 && nodes[i].unk_120 == 0 && nodes[i].unk_124 == 0);
        CHECK(nodes[i].scale[1] == 1.0f + i && nodes[i].trans[0] == set.r[i].trans[0]);
        flmatMul(p, nodes[i].world, nodes[i].inv); CHECK(is_ident(p));
    }
    CHECK(port_hier_link(nodes, nodes[0].child_p) == &nodes[1] && nodes[0].sibling_p == 0);
    CHECK(port_hier_link(nodes, nodes[1].sibling_p) == &nodes[2] && nodes[1].child_p == 0);
    CHECK(nodes[2].child_p == 0 && nodes[2].sibling_p == 0);
    flmatInit(l0); flmatRotXYZ33(l0, 0.1f, 0.2f, 0.3f); l0[3][0] = 1; l0[3][1] = 2; l0[3][2] = 3;
    flmatInit(l1); flmatRotXYZ33(l1, 0.5f, 0, 0); l1[3][1] = 10;
    flmatInit(l2); flmatRotXYZ33(l2, 0, 0.7f, 0); l2[3][0] = 4;
    CHECK(mat_eq(nodes[0].local, l0) && mat_eq(nodes[0].world, l0));
    memcpy(w0, nodes[0].world, sizeof w0);
    flmatMul(p, l1, w0); CHECK(mat_eq(nodes[1].world, p));
    flmatMul(p, l2, w0); CHECK(mat_eq(nodes[2].world, p)); /* sibling gets the parent's world, not node 1's */
    CHECK(flReleaseInitMotionSetHandle(h) == 1);
    CHECK(flGetHierarchyNum(h) == 0);
}

int main(void) {
    test_invert();
    test_hierarchy();
    printf("test_host_motion: %s (%d failures)\n", fails ? "FAIL" : "ok", fails);
    return fails != 0;
}
