/* Real-data check for the hierarchy shims: does what AR_set_model does with a stage/effect model entry's AHI
   (header +04) and prints every node. Usage: motion_test ENTRY.bin  (raw AFS02 entry, e.g. from tools/afs.py).
   Output: "trees T models M nodes N", then per node "i id mesh child sibling" + world (16 floats) + inv (16).
   tools/motion_ref.py runs it and compares with an independent Python pose. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_motion.h"

int flCreateInitMotionSetHandle(FLMotionDesc *desc);
int flReleaseInitMotionSetHandle(int h);
int flGetHierarchyNum(int h);
int flGetHierarchy(FLHierNode *nodes, int h);

int main(int argc, char **argv) {
    FILE *f; long len; uint8_t *d, *ahi; FLHierNode *nodes, *p; int trees, models, t, i, j, total = 0;
    if (argc < 2 || !(f = fopen(argv[1], "rb"))) { fprintf(stderr, "usage: motion_test ENTRY.bin\n"); return 2; }
    fseek(f, 0, SEEK_END); len = ftell(f); fseek(f, 0, SEEK_SET);
    d = malloc(len); if (fread(d, 1, len, f) != (size_t)len) return 2; fclose(f);
    ahi = d + (d[4] | d[5] << 8 | d[6] << 16 | (uint32_t)d[7] << 24); /* poladrs_change: offsets -> pointers */
    trees = plAHIGetTreeNum(ahi); models = plAHIGetModelNum(ahi);
    p = nodes = calloc(models + 1, sizeof *nodes);
    for (t = 0; t < trees; t++) { /* AR_set_model loop */
        FLMotionDesc desc; void *buf = malloc(plGetInitMotionSetSizeFromAHI(ahi, t)); int h, n;
        plCreateInitMotionSetFromAHI(&desc, buf, ahi, t);
        h = flCreateInitMotionSetHandle(&desc);
        free(buf); /* flReleaseFrame: the handle holds its own copy */
        flGetHierarchy(p, h);
        n = flGetHierarchyNum(h);
        if (total + n > models) { fprintf(stderr, "tree %d overflows %d models\n", t, models); return 1; }
        p += n; total += n;
        flReleaseInitMotionSetHandle(h);
    }
    printf("trees %d models %d nodes %d\n", trees, models, total);
    for (i = 0; i < total; i++) {
        FLHierNode *n = &nodes[i];
        printf("%d %d %d %d %d", i, n->id, n->mesh, n->child, n->sibling);
        for (j = 0; j < 16; j++) printf(" %.7g", n->world[j / 4][j % 4]);
        for (j = 0; j < 16; j++) printf(" %.7g", n->inv[j / 4][j % 4]);
        printf("\n");
    }
    return 0;
}
