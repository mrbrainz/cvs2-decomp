#ifndef PORT_MOTION_H
#define PORT_MOTION_H
/* flib hierarchy / init-motion-set handles (FLIB.md "Hierarchy and motion sets"). Layouts keep the PS2 offsets
   (asm/nonmatchings/flmatmul33, flgethierarchynum, convertmodelmeshamo/plInitPostureHierarchy). Field names are
   ours; only the offsets and the way flib fills them are read from the asm. */
#include <stdint.h>

/* Init motion set record (0x40), at set data + 0x10 + i * 0x40. */
typedef struct {
    int16_t  id;        /* +00 -> node +04 */
    uint16_t attr;      /* +02 -> node +1A (lhu) */
    int16_t  unk_04;    /* +04 unused by flGetHierarchyData */
    int16_t  unk_06;    /* +06 -> node +0A (child index, -1 none) */
    int16_t  unk_08;    /* +08 -> node +08 (sibling index, -1 none) */
    int16_t  unk_0A;    /* +0A -> node +18 */
    uint8_t  pad_0C[4];
    float    scale[3];  /* +10 -> node +12C (copied, not applied to the matrix; UNVERIFIED name) */
    uint8_t  pad_1C[4];
    float    rot[3];    /* +20 -> node +138, plmatRotXYZ33 angles */
    uint8_t  pad_2C[4];
    float    trans[3];  /* +30 -> node +144 and local matrix row 3 */
    uint8_t  pad_3C[4];
} FLMotionRec;

/* Set data header: +02 s16 node count, +0C u32 total byte size (copied by flCreateInitMotionSetHandle). */
typedef struct {
    int16_t  unk_00;
    int16_t  count;     /* +02 */
    uint8_t  pad_04[8];
    uint32_t size;      /* +0C */
    /* +10 FLMotionRec[count] */
} FLMotionSet;

/* Caller's descriptor (filled by plCreateInitMotionSetFromAHI, 0x18 bytes on the stack): only +08 is read. */
typedef struct {
    uint32_t unk_00, unk_04;
    FLMotionSet *data;  /* +08 (32-bit pointer on the PS2) */
} FLMotionDesc;

/* Hierarchy node (0x170): the caller passes an array of count nodes. Links +10/+14 are 32-bit pointers on the
   PS2 (stride arithmetic in the callers needs 0x170 exactly): on a 32-bit host they hold the pointer, on a 64-bit
   host the byte offset from node[0] + 1 (0 = none). Read them with port_hier_link(). */
typedef struct {
    uint32_t unk_00;
    int16_t  id;        /* +04 */
    int16_t  count;     /* +06 node count of the hierarchy */
    int16_t  sibling;   /* +08 index or -1 */
    int16_t  child;     /* +0A index or -1 */
    uint8_t  pad_0C[4];
    uint32_t sibling_p; /* +10 */
    uint32_t child_p;   /* +14 */
    int16_t  unk_18;    /* +18 */
    uint16_t attr;      /* +1A */
    uint32_t unk_1C;    /* +1C zeroed */
    uint8_t  pad_20[0x40];
    float    local[4][4]; /* +60 RotXYZ33(rot) with row 3 = trans */
    float    world[4][4]; /* +A0 local * parent world (plInitPostureHierarchy) */
    float    inv[4][4];   /* +E0 plmatInvert(world): bind-pose inverse */
    uint32_t unk_120, unk_124; /* zeroed */
    uint8_t  pad_128[4];
    float    scale[3];  /* +12C */
    float    rot[3];    /* +138 */
    float    trans[3];  /* +144 */
    uint8_t  pad_150[0x20];
} FLHierNode;

typedef char port_hier_node_size[sizeof(FLHierNode) == 0x170 ? 1 : -1];
typedef char port_motion_rec_size[sizeof(FLMotionRec) == 0x40 ? 1 : -1];

FLHierNode *port_hier_link(FLHierNode *base, uint32_t v);
void plmatInvert(float d[4][4], float s[4][4]);
#endif
