#ifndef PORT_ASSET_H
#define PORT_ASSET_H
/* Host asset loader (host_asset.c): texture sets from `tools/tex.py ptx` and models from `tools/clay.py pmd`
   (formats in those tools' docstrings). Disc-derived files stay under assets/ (gitignored). */
#include <stddef.h>
#include <stdint.h>

/* Creates one flTexture (+ flPalette for indexed pictures) per PTX picture through flCreateTextureFromMemory.
   out[i] = palette << 16 | texture, 0 when the picture was rejected (flib needs 32..1024 power-of-two sizes).
   Returns the picture count (<= max stored), -1 on a malformed buffer. */
int port_load_ptx(const void *buf, size_t len, unsigned *out, int max);
int port_load_ptx_file(const char *path, unsigned *out, int max);
void port_release_ptx(const unsigned *handles, int n);

typedef struct { uint32_t index, w, h; } PortPmdTex;
typedef struct { float diffuse[4], ambient[4], specular[4], power; int32_t texture; unsigned handle; } PortPmdMat;
typedef struct { float pos[3], nrm[3], st[2]; } PortPmdVtx;
typedef struct { uint32_t v[3], material; } PortPmdTri;
typedef struct { uint32_t n_vtx, n_tri, flags; PortPmdVtx *vtx; PortPmdTri *tri; } PortPmdMesh;
typedef struct { uint32_t n_tex, n_mat, n_mesh; PortPmdTex *tex; PortPmdMat *mat; PortPmdMesh *mesh; } PortPmd;

int port_load_pmd(const void *buf, size_t len, PortPmd *m);   /* 1 ok, 0 malformed (m left empty) */
void port_free_pmd(PortPmd *m);
/* Material texture -> flCTH value: material.texture names an AMO texture record by its `index`; the record's
   position k in the PMD texture list selects handles[k] (texture set exported in the same order; the
   ELF table pairing AMO entries with their texture entry is UNVERIFIED). Returns materials bound. */
int port_pmd_bind(PortPmd *m, const unsigned *handles, int n);
#endif
