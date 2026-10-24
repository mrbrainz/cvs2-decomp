#ifndef PORT_MOTION_H
#define PORT_MOTION_H
/* flib hierarchy / init-motion-set handles (FLIB.md "Hierarchy and motion sets"). Layouts keep the PS2 offsets
   (asm/nonmatchings/flmatmul33, flgethierarchynum, convertmodelmeshamo/plInitPostureHierarchy). Field names are
   ours; only the offsets and the way flib fills them are read from the asm. */
#include <stdint.h>

/* Init motion set record (0x40), at set data + 0x10 + i * 0x40. */
typedef struct {
    int16_t  id;        /* +00 -> node +04: AHI +00 (= the model's AHI index in every file checked) */
    uint16_t attr;      /* +02 -> node +1A (lhu): AHI +44, 0 in every file checked */
    int16_t  unk_04;    /* +04 unused by flGetHierarchyData */
    int16_t  child;     /* +06 -> node +0A: AHI child index - tree root, -1 none */
    int16_t  sibling;   /* +08 -> node +08: AHI sibling index - tree root, -1 none */
    int16_t  mesh;      /* +0A -> node +18: AHI +40, AMO model index, -1 (0xFFFF) = group node */
    uint8_t  pad_0C[4];
    float    scale[4];  /* +10 -> node +12C (copied, not applied to the matrix; UNVERIFIED name) */
    float    rot[4];    /* +20 -> node +138, plmatRotXYZ33 angles */
    float    trans[4];  /* +30 -> node +144 and local matrix row 3 (w = 1.0 in the files) */
} FLMotionRec;

/* Set data header: +02 s16 node count, +0C u32 total byte size (copied by flCreateInitMotionSetHandle). */
typedef struct {
    int16_t  unk_00;
    int16_t  count;     /* +02 */
    uint32_t rec_off;   /* +04 0x10 (plCreateInitMotionSetFromAHI) */
    uint32_t unk_08;    /* +08 0 */
    uint32_t size;      /* +0C */
    /* +10 FLMotionRec[count] */
} FLMotionSet;

/* Caller's descriptor (0x18 bytes on the stack): plCreateInitMotionSetFromAHI copies the set header's first 16
   bytes into it and then stores the set pointer at +08; flCreateInitMotionSetHandle reads only +08. */
typedef struct {
    uint32_t unk_00, unk_04;
    FLMotionSet *data;  /* +08 (32-bit pointer on the PS2) */
    uint32_t unk_0C;    /* (32-bit PS2: size) */
} FLMotionDesc;

/* AHI hierarchy file (AR_set_model: stage/effect model entry header +04, relocated): u32 flags (bit 31: block 0 is
   the tree table), u32 block count, u32 size; blocks {u32 type, u32 count, u32 size incl. this 12-byte header}
   from +0C. Type low byte 0 = tree table {u32 n, ...} with u32 root model index[n] at block +0C; other blocks are
   models (0x40000001 group, 0x40000002 mesh), data at block +0C: */
typedef struct {
    uint16_t id;        /* +00 */
    uint16_t pad_02;
    int32_t  parent;    /* +04 parent model index, -1 root (not read by flib; matches child/sibling chains) */
    int32_t  child;     /* +08 model index or -1 */
    int32_t  sibling;   /* +0C */
    float    scale[4];  /* +10 */
    float    rot[4];    /* +20 */
    float    trans[4];  /* +30 */
    uint16_t mesh;      /* +40 AMO model index, 0xFFFF none */
    uint16_t pad_42;
    uint16_t attr;      /* +44 */
} AHIModel;

int plAHIGetModelNum(const uint8_t *ahi);
int plAHIGetTreeNum(const uint8_t *ahi);
int plAHIGetTreeRootModel(const uint8_t *ahi, int tree);
int plAHIGetTreeModelNum(const uint8_t *ahi, int tree);
AHIModel *GetModelDataAHI(const uint8_t *ahi, int idx);
int plGetInitMotionSetSizeFromAHI(const uint8_t *ahi, int tree);
int plCreateInitMotionSetFromAHI(FLMotionDesc *desc, void *buf, const uint8_t *ahi, int tree);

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
    int16_t  mesh;      /* +18 AMO model index, -1 group node */
    uint16_t attr;      /* +1A */
    uint32_t unk_1C;    /* +1C zeroed */
    uint8_t  pad_20[0x40];
    float    local[4][4]; /* +60 RotXYZ33(rot) with row 3 = trans */
    float    world[4][4]; /* +A0 local * parent world (plInitPostureHierarchy) */
    float    inv[4][4];   /* +E0 plmatInvert(world): bind-pose inverse */
    uint32_t unk_120, unk_124; /* zeroed */
    uint8_t  pad_128[4];
    float    scale[3];  /* +12C (record +10; never applied by flib) */
    float    rot[3];    /* +138 */
    float    trans[3];  /* +144 */
    uint8_t  pad_150[0x20];
} FLHierNode;

typedef char port_hier_node_size[sizeof(FLHierNode) == 0x170 ? 1 : -1];
typedef char port_motion_rec_size[sizeof(FLMotionRec) == 0x40 ? 1 : -1];

FLHierNode *port_hier_link(FLHierNode *base, uint32_t v);
void plmatInvert(float d[4][4], float s[4][4]);
#endif
