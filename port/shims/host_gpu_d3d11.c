/* P103: Direct3D 11 under host_gpu_sdl3.c (see host_gpu_d3d11.h). The immediate context runs every call as it is made:
 * host_gpu_sdl3.c records its frame itself and issues it in order at the end, so command buffers and passes are only
 * tokens here, and D3D11 keeps released or overwritten resources alive for the GPU. Feature level 10_0 or above. d3d11.dll
 * is loaded at run time, so the game still starts (on Vulkan or the CPU raster) where it fails. */
#if defined(_WIN32) && defined(PORT_HAVE_SDL3_GPU)
#define PORT_D3D11_IMPL
#define COBJMACROS
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d11.h>   /* before d3d10.h: the Windows SDK rejects the other order */
#include <d3d10.h>   /* ID3D10Multithread */
#include <dxgi1_2.h>
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "host_gpu_d3d11.h"
#include "port_hal_dxbc.h"

/* own copies: no dxguid.lib */
static const GUID iid_tex2d = { 0x6f15aaf2, 0xd208, 0x4e89, { 0x9a, 0xb4, 0x48, 0x95, 0x35, 0xd3, 0x4f, 0x9c } };
static const GUID iid_dxgidev1 = { 0x77db970f, 0x6276, 0x48ba, { 0xba, 0x28, 0x07, 0x01, 0x43, 0xb4, 0x39, 0x2c } };
static const GUID iid_factory2 = { 0x50c83a1c, 0xe072, 0x4c48, { 0x87, 0xb0, 0x36, 0x30, 0xfa, 0x36, 0xa6, 0xd0 } };
static const GUID iid_mt = { 0x9b7e4e00, 0x342c, 0x4106, { 0xa1, 0x9f, 0x4f, 0x27, 0x04, 0xf6, 0x89, 0xf0 } };   /* ID3D10Multithread */

typedef struct Tex { ID3D11Texture2D *t; ID3D11ShaderResourceView *srv; ID3D11RenderTargetView *rtv; ID3D11DepthStencilView *dsv; int w, h; } Tex;
typedef struct Buf { ID3D11Buffer *b; Uint32 cap; } Buf;
/* mem: host memory, copied when an upload is issued. Downloads: the copy waits in `stage` until the buffer is mapped. */
typedef struct Xfer { uint8_t *mem; Uint32 size, off; ID3D11Texture2D *stage; int sw, sh, pending; } Xfer;
typedef struct Shader { ID3D11VertexShader *vs; ID3D11PixelShader *ps; const void *code; size_t size; } Shader;
typedef struct Pipe { ID3D11VertexShader *vs; ID3D11PixelShader *ps; ID3D11InputLayout *il; ID3D11BlendState *bs; ID3D11DepthStencilState *ds; UINT stride; } Pipe;
typedef struct Uni { ID3D11Buffer *b; uint8_t last[256]; Uint32 n; } Uni;

int port_d3d11;
static SDL_SharedObject *lib;
static ID3D11Device *dev;
static ID3D11DeviceContext *ctx;
static IDXGISwapChain1 *chain;
static SDL_Window *cwin;
static Tex back;
static int vsync = 1, acquired, lost;
static Uni vuni, funi;
static ID3D11RasterizerState *rs;
static ID3D11VertexShader *blit_vs;
static ID3D11PixelShader *blit_ps;
static ID3D11SamplerState *blit_samp[2];
static const Pipe *cur;
static ID3D11Buffer *vbound;
static UINT voff;
static float bconst[4];
static int token;
#define TOKEN(T) ((T *)&token)
#define DROP(T, p) do { if (p) { T##_Release(p); (p) = NULL; } } while (0)
#define RES(p) ((ID3D11Resource *)(p))

static int bad(const char *what, HRESULT hr) {
    if (SUCCEEDED(hr)) return 0;
    SDL_SetError("Direct3D 11 %s: 0x%08lx", what, (unsigned long)hr);
    return 1;
}

static void sampler_desc(D3D11_SAMPLER_DESC *d, int linear, D3D11_TEXTURE_ADDRESS_MODE u, D3D11_TEXTURE_ADDRESS_MODE v) {
    memset(d, 0, sizeof *d);
    d->Filter = linear ? D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT : D3D11_FILTER_MIN_MAG_MIP_POINT;
    d->AddressU = u; d->AddressV = v; d->AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    d->MaxAnisotropy = 1; d->ComparisonFunc = D3D11_COMPARISON_NEVER;
}

SDL_GPUDevice *port_d3d11_create(void) {
    static const D3D_FEATURE_LEVEL want[] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0 };
    D3D_FEATURE_LEVEL got = (D3D_FEATURE_LEVEL)0;
    ID3D10Multithread *mt = NULL;
    PFN_D3D11_CREATE_DEVICE create;
    D3D11_BUFFER_DESC bd = { 256, D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0 };
    D3D11_RASTERIZER_DESC rd = {0};
    D3D11_SAMPLER_DESC sd;
    if (!(lib = SDL_LoadObject("d3d11.dll"))) return NULL;
    port_d3d11 = 1;
    lost = acquired = 0; vsync = 1; cur = NULL; vuni.n = funi.n = 0;
    create = (PFN_D3D11_CREATE_DEVICE)SDL_LoadFunction(lib, "D3D11CreateDevice");
    if (!create || bad("device", create(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, getenv("CVS2_HAL_DEBUG") ? D3D11_CREATE_DEVICE_DEBUG : 0,
                                        want, 3, D3D11_SDK_VERSION, &dev, &got, &ctx))) goto fail;
    /* a crash report reads the last frame from another thread (P208) */
    if (bad("threads", ID3D11DeviceContext_QueryInterface(ctx, &iid_mt, (void **)&mt))) goto fail;
    mt->lpVtbl->SetMultithreadProtected(mt, TRUE);
    mt->lpVtbl->Release(mt);
    rd.FillMode = D3D11_FILL_SOLID; rd.CullMode = D3D11_CULL_NONE; rd.ScissorEnable = TRUE;   /* DepthClipEnable off, as SDL's default */
    if (bad("buffer", ID3D11Device_CreateBuffer(dev, &bd, NULL, &vuni.b)) || bad("buffer", ID3D11Device_CreateBuffer(dev, &bd, NULL, &funi.b)) ||
        bad("rasterizer", ID3D11Device_CreateRasterizerState(dev, &rd, &rs)) ||
        bad("shader", ID3D11Device_CreateVertexShader(dev, port_hal_blit_vs_dxbc, sizeof port_hal_blit_vs_dxbc, NULL, &blit_vs)) ||
        bad("shader", ID3D11Device_CreatePixelShader(dev, port_hal_blit_fs_dxbc, sizeof port_hal_blit_fs_dxbc, NULL, &blit_ps))) goto fail;
    for (int l = 0; l < 2; l++) {
        sampler_desc(&sd, l, D3D11_TEXTURE_ADDRESS_CLAMP, D3D11_TEXTURE_ADDRESS_CLAMP);
        if (bad("sampler", ID3D11Device_CreateSamplerState(dev, &sd, &blit_samp[l]))) goto fail;
    }
    fprintf(stderr, "[hal-d3d11] feature level %x.%x\n", (unsigned)got >> 12, ((unsigned)got >> 8) & 15);
    return (SDL_GPUDevice *)dev;
fail:
    fprintf(stderr, "[hal-d3d11] %s\n", SDL_GetError());
    d11_DestroyGPUDevice(NULL);
    return NULL;
}

static void drop_back(void) {
    DROP(ID3D11RenderTargetView, back.rtv);
    DROP(ID3D11Texture2D, back.t);
}

void d11_DestroyGPUDevice(SDL_GPUDevice *d) {
    (void)d;
    drop_back();
    DROP(IDXGISwapChain1, chain);
    DROP(ID3D11Buffer, vuni.b); DROP(ID3D11Buffer, funi.b);
    DROP(ID3D11RasterizerState, rs);
    DROP(ID3D11VertexShader, blit_vs); DROP(ID3D11PixelShader, blit_ps);
    DROP(ID3D11SamplerState, blit_samp[0]); DROP(ID3D11SamplerState, blit_samp[1]);
    if (ctx) { ID3D11DeviceContext_ClearState(ctx); ID3D11DeviceContext_Flush(ctx); }
    DROP(ID3D11DeviceContext, ctx);
    DROP(ID3D11Device, dev);
    if (lib) SDL_UnloadObject(lib);
    lib = NULL; cwin = NULL; vbound = NULL;
    port_d3d11 = 0;
}
const char *d11_GetGPUDeviceDriver(SDL_GPUDevice *d) { (void)d; return "direct3d11"; }
SDL_GPUShaderFormat d11_GetGPUShaderFormats(SDL_GPUDevice *d) { (void)d; return SDL_GPU_SHADERFORMAT_DXBC; }

/* ci->code must outlive the shader (the input layout is made from it) */
SDL_GPUShader *d11_CreateGPUShader(SDL_GPUDevice *d, const SDL_GPUShaderCreateInfo *ci) {
    Shader *s = calloc(1, sizeof *s);
    (void)d;
    if (!s) return NULL;
    s->code = ci->code; s->size = ci->code_size;
    if (bad("shader", ci->stage == SDL_GPU_SHADERSTAGE_VERTEX ? ID3D11Device_CreateVertexShader(dev, ci->code, ci->code_size, NULL, &s->vs)
                                                              : ID3D11Device_CreatePixelShader(dev, ci->code, ci->code_size, NULL, &s->ps))) { free(s); return NULL; }
    return (SDL_GPUShader *)s;
}
void d11_ReleaseGPUShader(SDL_GPUDevice *d, SDL_GPUShader *h) {
    Shader *s = (Shader *)h;
    (void)d;
    if (!s) return;
    DROP(ID3D11VertexShader, s->vs); DROP(ID3D11PixelShader, s->ps);
    free(s);
}

static D3D11_BLEND blend_factor(SDL_GPUBlendFactor f) {
    switch (f) {
    case SDL_GPU_BLENDFACTOR_ONE: return D3D11_BLEND_ONE;
    case SDL_GPU_BLENDFACTOR_SRC_ALPHA: return D3D11_BLEND_SRC_ALPHA;
    case SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA: return D3D11_BLEND_INV_SRC_ALPHA;
    case SDL_GPU_BLENDFACTOR_DST_ALPHA: return D3D11_BLEND_DEST_ALPHA;
    case SDL_GPU_BLENDFACTOR_ONE_MINUS_DST_ALPHA: return D3D11_BLEND_INV_DEST_ALPHA;
    case SDL_GPU_BLENDFACTOR_CONSTANT_COLOR: return D3D11_BLEND_BLEND_FACTOR;
    case SDL_GPU_BLENDFACTOR_ONE_MINUS_CONSTANT_COLOR: return D3D11_BLEND_INV_BLEND_FACTOR;
    default: return D3D11_BLEND_ZERO;
    }
}
static D3D11_BLEND_OP blend_op(SDL_GPUBlendOp o) {
    return o == SDL_GPU_BLENDOP_SUBTRACT ? D3D11_BLEND_OP_SUBTRACT : o == SDL_GPU_BLENDOP_REVERSE_SUBTRACT ? D3D11_BLEND_OP_REV_SUBTRACT : D3D11_BLEND_OP_ADD;
}

SDL_GPUGraphicsPipeline *d11_CreateGPUGraphicsPipeline(SDL_GPUDevice *d, const SDL_GPUGraphicsPipelineCreateInfo *ci) {
    const Shader *vs = (const Shader *)ci->vertex_shader, *ps = (const Shader *)ci->fragment_shader;
    const SDL_GPUColorTargetBlendState *b = &ci->target_info.color_target_descriptions[0].blend_state;
    const SDL_GPUVertexInputState *vi = &ci->vertex_input_state;
    const D3D11_DEPTH_STENCILOP_DESC keep = { D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP, D3D11_COMPARISON_ALWAYS };
    D3D11_INPUT_ELEMENT_DESC el[16];
    D3D11_BLEND_DESC bd = {0};
    D3D11_RENDER_TARGET_BLEND_DESC *rt = &bd.RenderTarget[0];
    D3D11_DEPTH_STENCIL_DESC dd = {0};
    Pipe *p = calloc(1, sizeof *p);
    (void)d;
    if (!p || vi->num_vertex_attributes > 16) { free(p); return NULL; }
    for (Uint32 i = 0; i < vi->num_vertex_attributes; i++) {   /* SPIRV-Cross names location n TEXCOORDn */
        const SDL_GPUVertexAttribute *a = &vi->vertex_attributes[i];
        memset(&el[i], 0, sizeof el[i]);
        el[i].SemanticName = "TEXCOORD"; el[i].SemanticIndex = a->location; el[i].AlignedByteOffset = a->offset;
        el[i].Format = a->format == SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3 ? DXGI_FORMAT_R32G32B32_FLOAT
                     : a->format == SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4 ? DXGI_FORMAT_R32G32B32A32_FLOAT : DXGI_FORMAT_R8G8B8A8_UNORM;
        el[i].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
    }
    rt->BlendEnable = b->enable_blend;
    rt->SrcBlend = blend_factor(b->src_color_blendfactor); rt->DestBlend = blend_factor(b->dst_color_blendfactor); rt->BlendOp = blend_op(b->color_blend_op);
    rt->SrcBlendAlpha = blend_factor(b->src_alpha_blendfactor); rt->DestBlendAlpha = blend_factor(b->dst_alpha_blendfactor); rt->BlendOpAlpha = blend_op(b->alpha_blend_op);
    rt->RenderTargetWriteMask = b->enable_color_write_mask ? b->color_write_mask : 15;   /* same bits */
    dd.DepthEnable = ci->depth_stencil_state.enable_depth_test;
    dd.DepthWriteMask = ci->depth_stencil_state.enable_depth_write ? D3D11_DEPTH_WRITE_MASK_ALL : D3D11_DEPTH_WRITE_MASK_ZERO;
    dd.DepthFunc = dd.DepthEnable ? (D3D11_COMPARISON_FUNC)((int)ci->depth_stencil_state.compare_op - (int)SDL_GPU_COMPAREOP_NEVER + (int)D3D11_COMPARISON_NEVER)
                                  : D3D11_COMPARISON_ALWAYS;   /* both enums in the same order */
    dd.FrontFace = dd.BackFace = keep;
    p->vs = vs->vs; p->ps = ps->ps;   /* the shaders are released after the pipelines */
    p->stride = vi->num_vertex_buffers ? vi->vertex_buffer_descriptions[0].pitch : 0;
    if (bad("input layout", ID3D11Device_CreateInputLayout(dev, el, vi->num_vertex_attributes, vs->code, vs->size, &p->il)) ||
        bad("blend state", ID3D11Device_CreateBlendState(dev, &bd, &p->bs)) ||
        bad("depth state", ID3D11Device_CreateDepthStencilState(dev, &dd, &p->ds))) {
        d11_ReleaseGPUGraphicsPipeline(d, (SDL_GPUGraphicsPipeline *)p);
        return NULL;
    }
    return (SDL_GPUGraphicsPipeline *)p;
}
void d11_ReleaseGPUGraphicsPipeline(SDL_GPUDevice *d, SDL_GPUGraphicsPipeline *h) {
    Pipe *p = (Pipe *)h;
    (void)d;
    if (!p) return;
    if (cur == p) cur = NULL;
    DROP(ID3D11InputLayout, p->il); DROP(ID3D11BlendState, p->bs); DROP(ID3D11DepthStencilState, p->ds);
    free(p);
}

SDL_GPUSampler *d11_CreateGPUSampler(SDL_GPUDevice *d, const SDL_GPUSamplerCreateInfo *ci) {
    D3D11_SAMPLER_DESC sd;
    ID3D11SamplerState *s = NULL;
    (void)d;
    sampler_desc(&sd, ci->mag_filter == SDL_GPU_FILTER_LINEAR,
                 ci->address_mode_u == SDL_GPU_SAMPLERADDRESSMODE_REPEAT ? D3D11_TEXTURE_ADDRESS_WRAP : D3D11_TEXTURE_ADDRESS_CLAMP,
                 ci->address_mode_v == SDL_GPU_SAMPLERADDRESSMODE_REPEAT ? D3D11_TEXTURE_ADDRESS_WRAP : D3D11_TEXTURE_ADDRESS_CLAMP);
    return bad("sampler", ID3D11Device_CreateSamplerState(dev, &sd, &s)) ? NULL : (SDL_GPUSampler *)s;
}
void d11_ReleaseGPUSampler(SDL_GPUDevice *d, SDL_GPUSampler *s) { (void)d; if (s) ID3D11SamplerState_Release((ID3D11SamplerState *)s); }

SDL_GPUTexture *d11_CreateGPUTexture(SDL_GPUDevice *d, const SDL_GPUTextureCreateInfo *ci) {
    const int depth = ci->format == SDL_GPU_TEXTUREFORMAT_D32_FLOAT;
    D3D11_TEXTURE2D_DESC td = { ci->width, ci->height, 1, 1, depth ? DXGI_FORMAT_D32_FLOAT : DXGI_FORMAT_R8G8B8A8_UNORM, { 1, 0 }, D3D11_USAGE_DEFAULT, 0, 0, 0 };
    Tex *t = calloc(1, sizeof *t);
    (void)d;
    if (!t) return NULL;
    if (depth) td.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    else td.BindFlags = D3D11_BIND_SHADER_RESOURCE | ((ci->usage & SDL_GPU_TEXTUREUSAGE_COLOR_TARGET) ? D3D11_BIND_RENDER_TARGET : 0);
    t->w = (int)ci->width; t->h = (int)ci->height;
    if (bad("texture", ID3D11Device_CreateTexture2D(dev, &td, NULL, &t->t)) ||
        (depth && bad("depth view", ID3D11Device_CreateDepthStencilView(dev, RES(t->t), NULL, &t->dsv))) ||
        (!depth && bad("texture view", ID3D11Device_CreateShaderResourceView(dev, RES(t->t), NULL, &t->srv))) ||
        ((td.BindFlags & D3D11_BIND_RENDER_TARGET) && bad("target view", ID3D11Device_CreateRenderTargetView(dev, RES(t->t), NULL, &t->rtv)))) {
        d11_ReleaseGPUTexture(d, (SDL_GPUTexture *)t);
        return NULL;
    }
    return (SDL_GPUTexture *)t;
}
void d11_ReleaseGPUTexture(SDL_GPUDevice *d, SDL_GPUTexture *h) {
    Tex *t = (Tex *)h;
    (void)d;
    if (!t) return;
    DROP(ID3D11ShaderResourceView, t->srv); DROP(ID3D11RenderTargetView, t->rtv); DROP(ID3D11DepthStencilView, t->dsv); DROP(ID3D11Texture2D, t->t);
    free(t);
}

/* Made at the first upload and grown as needed: each upload takes fresh memory in the driver, so the size matters. */
SDL_GPUBuffer *d11_CreateGPUBuffer(SDL_GPUDevice *d, const SDL_GPUBufferCreateInfo *ci) { (void)d; (void)ci; return (SDL_GPUBuffer *)calloc(1, sizeof(Buf)); }
void d11_ReleaseGPUBuffer(SDL_GPUDevice *d, SDL_GPUBuffer *h) {
    Buf *b = (Buf *)h;
    (void)d;
    if (b) { DROP(ID3D11Buffer, b->b); free(b); }
}
SDL_GPUTransferBuffer *d11_CreateGPUTransferBuffer(SDL_GPUDevice *d, const SDL_GPUTransferBufferCreateInfo *ci) {
    Xfer *x = calloc(1, sizeof *x);
    (void)d;
    if (x && !(x->mem = calloc(1, ci->size))) { free(x); x = NULL; }
    if (x) x->size = ci->size;
    else SDL_OutOfMemory();
    return (SDL_GPUTransferBuffer *)x;
}
void d11_ReleaseGPUTransferBuffer(SDL_GPUDevice *d, SDL_GPUTransferBuffer *h) {
    Xfer *x = (Xfer *)h;
    (void)d;
    if (!x) return;
    DROP(ID3D11Texture2D, x->stage);
    free(x->mem); free(x);
}
void *d11_MapGPUTransferBuffer(SDL_GPUDevice *d, SDL_GPUTransferBuffer *h, bool cycle) {
    Xfer *x = (Xfer *)h;
    D3D11_MAPPED_SUBRESOURCE m;
    (void)d; (void)cycle;
    if (x->pending && !bad("readback", ID3D11DeviceContext_Map(ctx, RES(x->stage), 0, D3D11_MAP_READ, 0, &m))) {   /* waits for the GPU */
        for (int y = 0; y < x->sh; y++) memcpy(x->mem + x->off + (size_t)y * x->sw * 4, (uint8_t *)m.pData + (size_t)y * m.RowPitch, (size_t)x->sw * 4);
        ID3D11DeviceContext_Unmap(ctx, RES(x->stage), 0);
    }
    x->pending = 0;
    return x->mem;
}
void d11_UnmapGPUTransferBuffer(SDL_GPUDevice *d, SDL_GPUTransferBuffer *t) { (void)d; (void)t; }

SDL_GPUCommandBuffer *d11_AcquireGPUCommandBuffer(SDL_GPUDevice *d) { (void)d; return TOKEN(SDL_GPUCommandBuffer); }
bool d11_SubmitGPUCommandBuffer(SDL_GPUCommandBuffer *c) {
    (void)c;
    if (!acquired) return true;
    acquired = 0;
    if (!bad("present", IDXGISwapChain1_Present(chain, vsync ? 1 : 0, 0))) return true;
    if (!lost) fprintf(stderr, "[hal-d3d11] %s (device 0x%08lx)\n", SDL_GetError(), (unsigned long)ID3D11Device_GetDeviceRemovedReason(dev));
    lost = 1;
    return false;
}
/* For a readback: no present may be skipped, and the map of the readback buffer does the waiting. */
SDL_GPUFence *d11_SubmitGPUCommandBufferAndAcquireFence(SDL_GPUCommandBuffer *c) { (void)d11_SubmitGPUCommandBuffer(c); return TOKEN(SDL_GPUFence); }
bool d11_WaitForGPUFences(SDL_GPUDevice *d, bool all, SDL_GPUFence *const *f, Uint32 n) { (void)d; (void)all; (void)f; (void)n; return true; }
void d11_ReleaseGPUFence(SDL_GPUDevice *d, SDL_GPUFence *f) { (void)d; (void)f; }
bool d11_WaitForGPUIdle(SDL_GPUDevice *d) { (void)d; return true; }

SDL_GPUCopyPass *d11_BeginGPUCopyPass(SDL_GPUCommandBuffer *c) { (void)c; return TOKEN(SDL_GPUCopyPass); }
void d11_EndGPUCopyPass(SDL_GPUCopyPass *p) { (void)p; }
void d11_UploadToGPUTexture(SDL_GPUCopyPass *p, const SDL_GPUTextureTransferInfo *src, const SDL_GPUTextureRegion *dst, bool cycle) {
    const D3D11_BOX box = { dst->x, dst->y, 0, dst->x + dst->w, dst->y + dst->h, 1 };
    (void)p; (void)cycle;
    ID3D11DeviceContext_UpdateSubresource(ctx, RES(((Tex *)dst->texture)->t), 0, &box, ((Xfer *)src->transfer_buffer)->mem + src->offset, src->pixels_per_row * 4, 0);
}
void d11_UploadToGPUBuffer(SDL_GPUCopyPass *p, const SDL_GPUTransferBufferLocation *src, const SDL_GPUBufferRegion *dst, bool cycle) {
    Buf *b = (Buf *)dst->buffer;
    D3D11_MAPPED_SUBRESOURCE m;
    (void)p; (void)cycle;
    if (dst->size > b->cap) {
        D3D11_BUFFER_DESC bd = { 0, D3D11_USAGE_DYNAMIC, D3D11_BIND_VERTEX_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0 };
        bd.ByteWidth = dst->size < (1u << 19) ? 1u << 20 : dst->size * 2;
        DROP(ID3D11Buffer, b->b);
        b->cap = 0;
        if (bad("vertex buffer", ID3D11Device_CreateBuffer(dev, &bd, NULL, &b->b))) return;
        b->cap = bd.ByteWidth;
    }
    if (bad("vertex buffer", ID3D11DeviceContext_Map(ctx, RES(b->b), 0, D3D11_MAP_WRITE_DISCARD, 0, &m))) return;
    memcpy(m.pData, ((Xfer *)src->transfer_buffer)->mem + src->offset, dst->size);
    ID3D11DeviceContext_Unmap(ctx, RES(b->b), 0);
}
void d11_CopyGPUTextureToTexture(SDL_GPUCopyPass *p, const SDL_GPUTextureLocation *src, const SDL_GPUTextureLocation *dst, Uint32 w, Uint32 h, Uint32 depth, bool cycle) {
    const D3D11_BOX box = { src->x, src->y, 0, src->x + w, src->y + h, 1 };
    (void)p; (void)depth; (void)cycle;
    ID3D11DeviceContext_CopySubresourceRegion(ctx, RES(((Tex *)dst->texture)->t), 0, dst->x, dst->y, 0, RES(((Tex *)src->texture)->t), 0, &box);
}
void d11_DownloadFromGPUTexture(SDL_GPUCopyPass *p, const SDL_GPUTextureRegion *src, const SDL_GPUTextureTransferInfo *dst) {
    Xfer *x = (Xfer *)dst->transfer_buffer;
    const D3D11_BOX box = { src->x, src->y, 0, src->x + src->w, src->y + src->h, 1 };
    (void)p;
    x->pending = 0;
    if (dst->offset + (size_t)src->w * src->h * 4 > x->size) return;
    if (!x->stage || x->sw != (int)src->w || x->sh != (int)src->h) {
        D3D11_TEXTURE2D_DESC td = { src->w, src->h, 1, 1, DXGI_FORMAT_R8G8B8A8_UNORM, { 1, 0 }, D3D11_USAGE_STAGING, 0, D3D11_CPU_ACCESS_READ, 0 };
        DROP(ID3D11Texture2D, x->stage);
        if (bad("readback texture", ID3D11Device_CreateTexture2D(dev, &td, NULL, &x->stage))) return;
        x->sw = (int)src->w; x->sh = (int)src->h;
    }
    ID3D11DeviceContext_CopySubresourceRegion(ctx, RES(x->stage), 0, 0, 0, 0, RES(((Tex *)src->texture)->t), 0, &box);
    x->off = dst->offset; x->pending = 1;
}

/* The whole source over the destination rectangle. Outside passes; the next pass binds its own state. */
void d11_BlitGPUTexture(SDL_GPUCommandBuffer *c, const SDL_GPUBlitInfo *bi) {
    Tex *s = (Tex *)bi->source.texture, *t = (Tex *)bi->destination.texture;
    const D3D11_VIEWPORT vp = { (float)bi->destination.x, (float)bi->destination.y, (float)bi->destination.w, (float)bi->destination.h, 0, 1 };
    const D3D11_RECT sc = { 0, 0, t->w, t->h };
    ID3D11ShaderResourceView *none = NULL;
    (void)c;
    if (bi->load_op == SDL_GPU_LOADOP_CLEAR) ID3D11DeviceContext_ClearRenderTargetView(ctx, t->rtv, &bi->clear_color.r);
    ID3D11DeviceContext_OMSetRenderTargets(ctx, 1, &t->rtv, NULL);
    ID3D11DeviceContext_OMSetBlendState(ctx, NULL, NULL, 0xFFFFFFFF);
    ID3D11DeviceContext_OMSetDepthStencilState(ctx, NULL, 0);
    ID3D11DeviceContext_RSSetState(ctx, rs);
    ID3D11DeviceContext_RSSetViewports(ctx, 1, &vp);
    ID3D11DeviceContext_RSSetScissorRects(ctx, 1, &sc);
    ID3D11DeviceContext_IASetInputLayout(ctx, NULL);
    ID3D11DeviceContext_IASetPrimitiveTopology(ctx, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ID3D11DeviceContext_VSSetShader(ctx, blit_vs, NULL, 0);
    ID3D11DeviceContext_PSSetShader(ctx, blit_ps, NULL, 0);
    ID3D11DeviceContext_PSSetShaderResources(ctx, 0, 1, &s->srv);
    ID3D11DeviceContext_PSSetSamplers(ctx, 0, 1, &blit_samp[bi->filter == SDL_GPU_FILTER_LINEAR]);
    ID3D11DeviceContext_Draw(ctx, 3, 0);
    ID3D11DeviceContext_PSSetShaderResources(ctx, 0, 1, &none);   /* the source is drawn to next */
    ID3D11DeviceContext_OMSetRenderTargets(ctx, 0, NULL, NULL);
    cur = NULL;
}

SDL_GPURenderPass *d11_BeginGPURenderPass(SDL_GPUCommandBuffer *c, const SDL_GPUColorTargetInfo *ct, Uint32 n, const SDL_GPUDepthStencilTargetInfo *dt) {
    Tex *t = (Tex *)ct->texture, *z = dt ? (Tex *)dt->texture : NULL;
    const D3D11_VIEWPORT vp = { 0, 0, (float)t->w, (float)t->h, 0, 1 };
    const D3D11_RECT sc = { 0, 0, t->w, t->h };
    (void)c; (void)n;
    if (ct->load_op == SDL_GPU_LOADOP_CLEAR) ID3D11DeviceContext_ClearRenderTargetView(ctx, t->rtv, &ct->clear_color.r);
    if (z && dt->load_op == SDL_GPU_LOADOP_CLEAR) ID3D11DeviceContext_ClearDepthStencilView(ctx, z->dsv, D3D11_CLEAR_DEPTH, dt->clear_depth, 0);
    ID3D11DeviceContext_OMSetRenderTargets(ctx, 1, &t->rtv, z ? z->dsv : NULL);
    ID3D11DeviceContext_RSSetState(ctx, rs);
    ID3D11DeviceContext_RSSetViewports(ctx, 1, &vp);
    ID3D11DeviceContext_RSSetScissorRects(ctx, 1, &sc);
    ID3D11DeviceContext_IASetPrimitiveTopology(ctx, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ID3D11DeviceContext_VSSetConstantBuffers(ctx, 0, 1, &vuni.b);
    ID3D11DeviceContext_PSSetConstantBuffers(ctx, 0, 1, &funi.b);
    cur = NULL;
    memset(bconst, 0, sizeof bconst);
    return TOKEN(SDL_GPURenderPass);
}
void d11_EndGPURenderPass(SDL_GPURenderPass *p) { (void)p; ID3D11DeviceContext_OMSetRenderTargets(ctx, 0, NULL, NULL); }

void d11_BindGPUVertexBuffers(SDL_GPURenderPass *p, Uint32 slot, const SDL_GPUBufferBinding *b, Uint32 n) {
    (void)p; (void)slot; (void)n;
    vbound = ((Buf *)b->buffer)->b; voff = b->offset;   /* bound with the pipeline, which has the stride */
}
void d11_BindGPUGraphicsPipeline(SDL_GPURenderPass *p, SDL_GPUGraphicsPipeline *h) {
    const Pipe *q = (const Pipe *)h;
    (void)p;
    ID3D11DeviceContext_IASetVertexBuffers(ctx, 0, 1, &vbound, &q->stride, &voff);
    ID3D11DeviceContext_IASetInputLayout(ctx, q->il);
    ID3D11DeviceContext_VSSetShader(ctx, q->vs, NULL, 0);
    ID3D11DeviceContext_PSSetShader(ctx, q->ps, NULL, 0);
    ID3D11DeviceContext_OMSetBlendState(ctx, q->bs, bconst, 0xFFFFFFFF);
    ID3D11DeviceContext_OMSetDepthStencilState(ctx, q->ds, 0);
    cur = q;
}
void d11_BindGPUFragmentSamplers(SDL_GPURenderPass *p, Uint32 slot, const SDL_GPUTextureSamplerBinding *b, Uint32 n) {
    ID3D11ShaderResourceView *v[4];
    ID3D11SamplerState *s[4];
    (void)p;
    if (n > 4) n = 4;
    for (Uint32 i = 0; i < n; i++) { v[i] = ((Tex *)b[i].texture)->srv; s[i] = (ID3D11SamplerState *)b[i].sampler; }
    ID3D11DeviceContext_PSSetShaderResources(ctx, slot, n, v);
    ID3D11DeviceContext_PSSetSamplers(ctx, slot, n, s);
}
void d11_SetGPUBlendConstants(SDL_GPURenderPass *p, SDL_FColor c) {
    (void)p;
    if (!memcmp(bconst, &c, sizeof bconst)) return;
    memcpy(bconst, &c, sizeof bconst);
    if (cur) ID3D11DeviceContext_OMSetBlendState(ctx, cur->bs, bconst, 0xFFFFFFFF);
}
void d11_SetGPUScissor(SDL_GPURenderPass *p, const SDL_Rect *r) {
    const D3D11_RECT sc = { r->x, r->y, r->x + r->w, r->y + r->h };
    (void)p;
    ID3D11DeviceContext_RSSetScissorRects(ctx, 1, &sc);
}
static void push(Uni *u, const void *data, Uint32 n) {
    D3D11_MAPPED_SUBRESOURCE m;
    if (n > sizeof u->last || (n == u->n && !memcmp(u->last, data, n))) return;
    if (bad("uniforms", ID3D11DeviceContext_Map(ctx, RES(u->b), 0, D3D11_MAP_WRITE_DISCARD, 0, &m))) return;
    memcpy(m.pData, data, n);
    ID3D11DeviceContext_Unmap(ctx, RES(u->b), 0);
    memcpy(u->last, data, n); u->n = n;
}
void d11_PushGPUVertexUniformData(SDL_GPUCommandBuffer *c, Uint32 slot, const void *data, Uint32 n) { (void)c; (void)slot; push(&vuni, data, n); }
void d11_PushGPUFragmentUniformData(SDL_GPUCommandBuffer *c, Uint32 slot, const void *data, Uint32 n) { (void)c; (void)slot; push(&funi, data, n); }
void d11_DrawGPUPrimitives(SDL_GPURenderPass *p, Uint32 nv, Uint32 ni, Uint32 first, Uint32 firsti) { (void)p; (void)ni; (void)firsti; ID3D11DeviceContext_Draw(ctx, nv, first); }

bool d11_ClaimWindowForGPUDevice(SDL_GPUDevice *d, SDL_Window *w) {
    HWND hwnd = (HWND)SDL_GetPointerProperty(SDL_GetWindowProperties(w), SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
    IDXGIDevice1 *dx = NULL;
    IDXGIAdapter *ad = NULL;
    IDXGIFactory2 *fa = NULL;
    DXGI_SWAP_CHAIN_DESC1 sd = {0};
    (void)d;
    if (!hwnd) return SDL_SetError("Direct3D 11: not a Windows window");
    sd.Format = DXGI_FORMAT_R8G8B8A8_UNORM; sd.SampleDesc.Count = 1; sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.BufferCount = 2; sd.Scaling = DXGI_SCALING_STRETCH; sd.SwapEffect = (DXGI_SWAP_EFFECT)4;   /* DXGI_SWAP_EFFECT_FLIP_DISCARD (Windows 10) */
    if (!bad("DXGI device", ID3D11Device_QueryInterface(dev, &iid_dxgidev1, (void **)&dx)) && !bad("adapter", IDXGIDevice1_GetAdapter(dx, &ad)) &&
        !bad("factory", IDXGIAdapter_GetParent(ad, &iid_factory2, (void **)&fa))) {
        HRESULT hr = IDXGIFactory2_CreateSwapChainForHwnd(fa, (IUnknown *)dev, hwnd, &sd, NULL, NULL, &chain);
        if (FAILED(hr)) {
            sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD; sd.BufferCount = 1;
            hr = IDXGIFactory2_CreateSwapChainForHwnd(fa, (IUnknown *)dev, hwnd, &sd, NULL, NULL, &chain);
        }
        if (!bad("swap chain", hr)) {
            IDXGIDevice1_SetMaximumFrameLatency(dx, 2);   /* as SDL's GPU API */
            IDXGIFactory2_MakeWindowAssociation(fa, hwnd, DXGI_MWA_NO_WINDOW_CHANGES | DXGI_MWA_NO_ALT_ENTER);   /* F11 is ours */
            cwin = w;
        }
    }
    DROP(IDXGIFactory2, fa); DROP(IDXGIAdapter, ad); DROP(IDXGIDevice1, dx);
    return chain != NULL;
}
void d11_ReleaseWindowFromGPUDevice(SDL_GPUDevice *d, SDL_Window *w) {
    (void)d; (void)w;
    drop_back();
    ID3D11DeviceContext_ClearState(ctx);
    DROP(IDXGISwapChain1, chain);
    ID3D11DeviceContext_Flush(ctx);
    cwin = NULL;
}
/* Without vsync a flip-model window shows the newest frame and never tears: SDL's "mailbox". */
bool d11_WindowSupportsGPUPresentMode(SDL_GPUDevice *d, SDL_Window *w, SDL_GPUPresentMode m) { (void)d; (void)w; return m != SDL_GPU_PRESENTMODE_IMMEDIATE; }
bool d11_SetGPUSwapchainParameters(SDL_GPUDevice *d, SDL_Window *w, SDL_GPUSwapchainComposition s, SDL_GPUPresentMode m) {
    (void)d; (void)w; (void)s;
    vsync = m == SDL_GPU_PRESENTMODE_VSYNC;
    return true;
}
/* *t stays NULL (nothing drawn, nothing presented) while the window is minimised or after an error. */
bool d11_WaitAndAcquireGPUSwapchainTexture(SDL_GPUCommandBuffer *c, SDL_Window *w, SDL_GPUTexture **t, Uint32 *tw, Uint32 *th) {
    int pw = 0, ph = 0;
    (void)c;
    *t = NULL;
    if (!chain || lost || w != cwin) return false;
    if ((SDL_GetWindowFlags(w) & SDL_WINDOW_MINIMIZED) || !SDL_GetWindowSizeInPixels(w, &pw, &ph) || pw <= 0 || ph <= 0) return true;
    if (!back.rtv || back.w != pw || back.h != ph) {
        drop_back();
        if (bad("resize", IDXGISwapChain1_ResizeBuffers(chain, 0, (UINT)pw, (UINT)ph, DXGI_FORMAT_UNKNOWN, 0)) ||
            bad("back buffer", IDXGISwapChain1_GetBuffer(chain, 0, &iid_tex2d, (void **)&back.t)) ||
            bad("back buffer", ID3D11Device_CreateRenderTargetView(dev, RES(back.t), NULL, &back.rtv))) { drop_back(); return false; }
        back.w = pw; back.h = ph;
    }
    acquired = 1;
    *t = (SDL_GPUTexture *)&back; *tw = (Uint32)pw; *th = (Uint32)ph;
    return true;
}
#else
typedef int port_d3d11_unused;   /* not an empty file: other builds compile every shim */
#endif
