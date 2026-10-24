/* flib hierarchy / init-motion-set handles (FLIB.md "Hierarchy and motion sets").
   Read from asm/nonmatchings/flmatmul33 (flCreateInitMotionSetHandle, flReleaseInitMotionSetHandle,
   flGetHierarchy, flGetHierarchyData), flgethierarchynum, convertmodelmeshamo/plInitPostureHierarchy,
   plmatinit/plmatInvert. Game callers: AR_set_model, AR_set_effect_model (asm). */
#include <math.h>
#include <stdint.h>
#include <string.h>
#include "port_motion.h"

typedef float FMATRIX[4][4];
int flPS2GetSystemMemoryHandle(int size, int type);
void *flPS2GetSystemBuffAdrs(int h);
int flPS2ReleaseSystemMemory(int h);
void flmatInit(FMATRIX m);
void flmatMul(FMATRIX d, FMATRIX a, FMATRIX b);
void flmatRotXYZ33(FMATRIX m, float x, float y, float z); /* = plmatRotXYZ33 (plvecRot* compute the same rows) */

static uint32_t link_of(FLHierNode *base, FLHierNode *n) {
    if (sizeof(void *) == 4) return (uint32_t)(uintptr_t)n;
    return (uint32_t)((uint8_t *)n - (uint8_t *)base) + 1;
}
FLHierNode *port_hier_link(FLHierNode *base, uint32_t v) {
    if (!v) return 0;
    if (sizeof(void *) == 4) return (FLHierNode *)(uintptr_t)v;
    return (FLHierNode *)((uint8_t *)base + v - 1);
}

/* System handle (type 3) holding a byte copy of desc->data (size at +0C). */
int flCreateInitMotionSetHandle(FLMotionDesc *desc) {
    FLMotionSet *set = desc->data;
    int h = flPS2GetSystemMemoryHandle((int)set->size, 3);
    uint8_t *dst = flPS2GetSystemBuffAdrs(h);
    if (dst) memcpy(dst, set, set->size); /* PS2 copies without checking */
    return h;
}
int flReleaseInitMotionSetHandle(int h) { flPS2ReleaseSystemMemory(h); return 1; }
int flGetHierarchyNum(int h) {
    FLMotionSet *set = flPS2GetSystemBuffAdrs(h);
    return set ? set->count : 0;
}

/* d = inverse of s for s = diag(l) * R with translation (rows of the 3x3 are R's rows scaled by l_i):
   d[i][j] = R[j][i] / l_j / l_j, d[3][j] = -(t . R col j) / l_j, column 3 copied from identity. */
void plmatInvert(FMATRIX d, FMATRIX s) {
    float l[3], t[4][4]; int i, j;
    for (i = 0; i < 3; i++) l[i] = (float)sqrt(s[i][0] * s[i][0] + s[i][1] * s[i][1] + s[i][2] * s[i][2]);
    flmatInit(t);
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++) t[i][j] = s[j][i] / l[j];
    for (j = 0; j < 3; j++) t[3][j] = -s[3][0] * t[0][j] + -s[3][1] * t[1][j] + -s[3][2] * t[2][j];
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) d[i][j] = t[i][j] / l[j];
        d[i][3] = t[i][3];
    }
}

static void init_posture(FLHierNode *base, FLHierNode *n, FMATRIX parent) {
    FLHierNode *c;
    flmatMul(n->world, n->local, parent);
    plmatInvert(n->inv, n->world);
    if ((c = port_hier_link(base, n->child_p))) init_posture(base, c, n->world);
    if ((c = port_hier_link(base, n->sibling_p))) init_posture(base, c, parent);
}

void flGetHierarchyData(FLHierNode *n, FLMotionSet *set, int i) {
    FLMotionRec *r = (FLMotionRec *)((uint8_t *)set + 0x10) + i;
    flmatInit(n->local);
    flmatRotXYZ33(n->local, r->rot[0], r->rot[1], r->rot[2]);
    n->local[3][0] = r->trans[0]; n->local[3][1] = r->trans[1]; n->local[3][2] = r->trans[2];
    n->unk_18 = r->unk_0A;
    n->id = r->id;
    n->attr = r->attr;
    n->child = r->unk_06;
    n->sibling = r->unk_08;
    memcpy(n->scale, r->scale, sizeof n->scale);
    memcpy(n->rot, r->rot, sizeof n->rot);
    memcpy(n->trans, r->trans, sizeof n->trans);
    n->unk_124 = n->unk_120 = 0;
}

/* Fills nodes[0..count) from handle h, links child/sibling indices, then poses from node 0. Always 1
   (PS2 dereferences a NULL buffer; host returns 1 without touching nodes). */
int flGetHierarchy(FLHierNode *nodes, int h) {
    FLMotionSet *set = flPS2GetSystemBuffAdrs(h);
    FMATRIX id; int i, n;
    if (!set) return 1;
    n = set->count;
    for (i = 0; i < n; i++) {
        nodes[i].count = (int16_t)n;
        nodes[i].sibling = nodes[i].child = -1;
        nodes[i].sibling_p = nodes[i].child_p = 0;
        nodes[i].unk_120 = nodes[i].unk_124 = 0;
        nodes[i].unk_1C = 0;
        flmatInit(nodes[i].local);
    }
    for (i = 0; i < n; i++) flGetHierarchyData(&nodes[i], set, i);
    for (i = 0; i < n; i++) {
        if (nodes[i].child != -1) nodes[i].child_p = link_of(nodes, &nodes[nodes[i].child]);
        if (nodes[i].sibling != -1) nodes[i].sibling_p = link_of(nodes, &nodes[nodes[i].sibling]);
    }
    flmatInit(id);
    if (n > 0) init_posture(nodes, nodes, id); /* PS2 poses node 0 even when n <= 0 */
    return 1;
}
