/* P103: the SDL GPU calls host_gpu_sdl3.c makes, on Direct3D 11 (host_gpu_d3d11.c). SDL's GPU API has no Direct3D 11
 * driver, and Direct3D 11 comes with every Windows 10 and 11. Include after SDL.h: on Windows each call below goes to
 * d11_* while port_d3d11 is set, else to SDL. Only what host_gpu_sdl3.c uses is implemented. */
#pragma once
#ifdef _WIN32
extern int port_d3d11;
SDL_GPUDevice *port_d3d11_create(void);   /* sets port_d3d11; NULL when there is no usable GPU */

void d11_DestroyGPUDevice(SDL_GPUDevice *d);
const char *d11_GetGPUDeviceDriver(SDL_GPUDevice *d);
SDL_GPUShaderFormat d11_GetGPUShaderFormats(SDL_GPUDevice *d);
SDL_GPUShader *d11_CreateGPUShader(SDL_GPUDevice *d, const SDL_GPUShaderCreateInfo *ci);
void d11_ReleaseGPUShader(SDL_GPUDevice *d, SDL_GPUShader *h);
SDL_GPUGraphicsPipeline *d11_CreateGPUGraphicsPipeline(SDL_GPUDevice *d, const SDL_GPUGraphicsPipelineCreateInfo *ci);
void d11_ReleaseGPUGraphicsPipeline(SDL_GPUDevice *d, SDL_GPUGraphicsPipeline *h);
SDL_GPUSampler *d11_CreateGPUSampler(SDL_GPUDevice *d, const SDL_GPUSamplerCreateInfo *ci);
void d11_ReleaseGPUSampler(SDL_GPUDevice *d, SDL_GPUSampler *s);
SDL_GPUTexture *d11_CreateGPUTexture(SDL_GPUDevice *d, const SDL_GPUTextureCreateInfo *ci);
void d11_ReleaseGPUTexture(SDL_GPUDevice *d, SDL_GPUTexture *h);
SDL_GPUBuffer *d11_CreateGPUBuffer(SDL_GPUDevice *d, const SDL_GPUBufferCreateInfo *ci);
void d11_ReleaseGPUBuffer(SDL_GPUDevice *d, SDL_GPUBuffer *h);
SDL_GPUTransferBuffer *d11_CreateGPUTransferBuffer(SDL_GPUDevice *d, const SDL_GPUTransferBufferCreateInfo *ci);
void d11_ReleaseGPUTransferBuffer(SDL_GPUDevice *d, SDL_GPUTransferBuffer *h);
void *d11_MapGPUTransferBuffer(SDL_GPUDevice *d, SDL_GPUTransferBuffer *h, bool cycle);
void d11_UnmapGPUTransferBuffer(SDL_GPUDevice *d, SDL_GPUTransferBuffer *t);
SDL_GPUCommandBuffer *d11_AcquireGPUCommandBuffer(SDL_GPUDevice *d);
bool d11_SubmitGPUCommandBuffer(SDL_GPUCommandBuffer *c);
SDL_GPUFence *d11_SubmitGPUCommandBufferAndAcquireFence(SDL_GPUCommandBuffer *c);
bool d11_WaitForGPUFences(SDL_GPUDevice *d, bool all, SDL_GPUFence *const *f, Uint32 n);
void d11_ReleaseGPUFence(SDL_GPUDevice *d, SDL_GPUFence *f);
bool d11_WaitForGPUIdle(SDL_GPUDevice *d);
SDL_GPUCopyPass *d11_BeginGPUCopyPass(SDL_GPUCommandBuffer *c);
void d11_EndGPUCopyPass(SDL_GPUCopyPass *p);
void d11_UploadToGPUTexture(SDL_GPUCopyPass *p, const SDL_GPUTextureTransferInfo *src, const SDL_GPUTextureRegion *dst, bool cycle);
void d11_UploadToGPUBuffer(SDL_GPUCopyPass *p, const SDL_GPUTransferBufferLocation *src, const SDL_GPUBufferRegion *dst, bool cycle);
void d11_CopyGPUTextureToTexture(SDL_GPUCopyPass *p, const SDL_GPUTextureLocation *src, const SDL_GPUTextureLocation *dst, Uint32 w, Uint32 h, Uint32 depth, bool cycle);
void d11_DownloadFromGPUTexture(SDL_GPUCopyPass *p, const SDL_GPUTextureRegion *src, const SDL_GPUTextureTransferInfo *dst);
void d11_BlitGPUTexture(SDL_GPUCommandBuffer *c, const SDL_GPUBlitInfo *bi);
SDL_GPURenderPass *d11_BeginGPURenderPass(SDL_GPUCommandBuffer *c, const SDL_GPUColorTargetInfo *ct, Uint32 n, const SDL_GPUDepthStencilTargetInfo *dt);
void d11_EndGPURenderPass(SDL_GPURenderPass *p);
void d11_BindGPUVertexBuffers(SDL_GPURenderPass *p, Uint32 slot, const SDL_GPUBufferBinding *b, Uint32 n);
void d11_BindGPUGraphicsPipeline(SDL_GPURenderPass *p, SDL_GPUGraphicsPipeline *h);
void d11_BindGPUFragmentSamplers(SDL_GPURenderPass *p, Uint32 slot, const SDL_GPUTextureSamplerBinding *b, Uint32 n);
void d11_SetGPUBlendConstants(SDL_GPURenderPass *p, SDL_FColor c);
void d11_SetGPUScissor(SDL_GPURenderPass *p, const SDL_Rect *r);
void d11_PushGPUVertexUniformData(SDL_GPUCommandBuffer *c, Uint32 slot, const void *data, Uint32 n);
void d11_PushGPUFragmentUniformData(SDL_GPUCommandBuffer *c, Uint32 slot, const void *data, Uint32 n);
void d11_DrawGPUPrimitives(SDL_GPURenderPass *p, Uint32 nv, Uint32 ni, Uint32 first, Uint32 firsti);
bool d11_ClaimWindowForGPUDevice(SDL_GPUDevice *d, SDL_Window *w);
void d11_ReleaseWindowFromGPUDevice(SDL_GPUDevice *d, SDL_Window *w);
bool d11_WindowSupportsGPUPresentMode(SDL_GPUDevice *d, SDL_Window *w, SDL_GPUPresentMode m);
bool d11_SetGPUSwapchainParameters(SDL_GPUDevice *d, SDL_Window *w, SDL_GPUSwapchainComposition s, SDL_GPUPresentMode m);
bool d11_WaitAndAcquireGPUSwapchainTexture(SDL_GPUCommandBuffer *c, SDL_Window *w, SDL_GPUTexture **t, Uint32 *tw, Uint32 *th);

#ifndef PORT_D3D11_IMPL
/* (SDL_x) in brackets is SDL's own function, not the macro */
#define D11_OR_SDL(f, ...) (port_d3d11 ? d11_##f(__VA_ARGS__) : (SDL_##f)(__VA_ARGS__))
#define SDL_DestroyGPUDevice(...) D11_OR_SDL(DestroyGPUDevice, __VA_ARGS__)
#define SDL_GetGPUDeviceDriver(...) D11_OR_SDL(GetGPUDeviceDriver, __VA_ARGS__)
#define SDL_GetGPUShaderFormats(...) D11_OR_SDL(GetGPUShaderFormats, __VA_ARGS__)
#define SDL_CreateGPUShader(...) D11_OR_SDL(CreateGPUShader, __VA_ARGS__)
#define SDL_ReleaseGPUShader(...) D11_OR_SDL(ReleaseGPUShader, __VA_ARGS__)
#define SDL_CreateGPUGraphicsPipeline(...) D11_OR_SDL(CreateGPUGraphicsPipeline, __VA_ARGS__)
#define SDL_ReleaseGPUGraphicsPipeline(...) D11_OR_SDL(ReleaseGPUGraphicsPipeline, __VA_ARGS__)
#define SDL_CreateGPUSampler(...) D11_OR_SDL(CreateGPUSampler, __VA_ARGS__)
#define SDL_ReleaseGPUSampler(...) D11_OR_SDL(ReleaseGPUSampler, __VA_ARGS__)
#define SDL_CreateGPUTexture(...) D11_OR_SDL(CreateGPUTexture, __VA_ARGS__)
#define SDL_ReleaseGPUTexture(...) D11_OR_SDL(ReleaseGPUTexture, __VA_ARGS__)
#define SDL_CreateGPUBuffer(...) D11_OR_SDL(CreateGPUBuffer, __VA_ARGS__)
#define SDL_ReleaseGPUBuffer(...) D11_OR_SDL(ReleaseGPUBuffer, __VA_ARGS__)
#define SDL_CreateGPUTransferBuffer(...) D11_OR_SDL(CreateGPUTransferBuffer, __VA_ARGS__)
#define SDL_ReleaseGPUTransferBuffer(...) D11_OR_SDL(ReleaseGPUTransferBuffer, __VA_ARGS__)
#define SDL_MapGPUTransferBuffer(...) D11_OR_SDL(MapGPUTransferBuffer, __VA_ARGS__)
#define SDL_UnmapGPUTransferBuffer(...) D11_OR_SDL(UnmapGPUTransferBuffer, __VA_ARGS__)
#define SDL_AcquireGPUCommandBuffer(...) D11_OR_SDL(AcquireGPUCommandBuffer, __VA_ARGS__)
#define SDL_SubmitGPUCommandBuffer(...) D11_OR_SDL(SubmitGPUCommandBuffer, __VA_ARGS__)
#define SDL_SubmitGPUCommandBufferAndAcquireFence(...) D11_OR_SDL(SubmitGPUCommandBufferAndAcquireFence, __VA_ARGS__)
#define SDL_WaitForGPUFences(...) D11_OR_SDL(WaitForGPUFences, __VA_ARGS__)
#define SDL_ReleaseGPUFence(...) D11_OR_SDL(ReleaseGPUFence, __VA_ARGS__)
#define SDL_WaitForGPUIdle(...) D11_OR_SDL(WaitForGPUIdle, __VA_ARGS__)
#define SDL_BeginGPUCopyPass(...) D11_OR_SDL(BeginGPUCopyPass, __VA_ARGS__)
#define SDL_EndGPUCopyPass(...) D11_OR_SDL(EndGPUCopyPass, __VA_ARGS__)
#define SDL_UploadToGPUTexture(...) D11_OR_SDL(UploadToGPUTexture, __VA_ARGS__)
#define SDL_UploadToGPUBuffer(...) D11_OR_SDL(UploadToGPUBuffer, __VA_ARGS__)
#define SDL_CopyGPUTextureToTexture(...) D11_OR_SDL(CopyGPUTextureToTexture, __VA_ARGS__)
#define SDL_DownloadFromGPUTexture(...) D11_OR_SDL(DownloadFromGPUTexture, __VA_ARGS__)
#define SDL_BlitGPUTexture(...) D11_OR_SDL(BlitGPUTexture, __VA_ARGS__)
#define SDL_BeginGPURenderPass(...) D11_OR_SDL(BeginGPURenderPass, __VA_ARGS__)
#define SDL_EndGPURenderPass(...) D11_OR_SDL(EndGPURenderPass, __VA_ARGS__)
#define SDL_BindGPUVertexBuffers(...) D11_OR_SDL(BindGPUVertexBuffers, __VA_ARGS__)
#define SDL_BindGPUGraphicsPipeline(...) D11_OR_SDL(BindGPUGraphicsPipeline, __VA_ARGS__)
#define SDL_BindGPUFragmentSamplers(...) D11_OR_SDL(BindGPUFragmentSamplers, __VA_ARGS__)
#define SDL_SetGPUBlendConstants(...) D11_OR_SDL(SetGPUBlendConstants, __VA_ARGS__)
#define SDL_SetGPUScissor(...) D11_OR_SDL(SetGPUScissor, __VA_ARGS__)
#define SDL_PushGPUVertexUniformData(...) D11_OR_SDL(PushGPUVertexUniformData, __VA_ARGS__)
#define SDL_PushGPUFragmentUniformData(...) D11_OR_SDL(PushGPUFragmentUniformData, __VA_ARGS__)
#define SDL_DrawGPUPrimitives(...) D11_OR_SDL(DrawGPUPrimitives, __VA_ARGS__)
#define SDL_ClaimWindowForGPUDevice(...) D11_OR_SDL(ClaimWindowForGPUDevice, __VA_ARGS__)
#define SDL_ReleaseWindowFromGPUDevice(...) D11_OR_SDL(ReleaseWindowFromGPUDevice, __VA_ARGS__)
#define SDL_WindowSupportsGPUPresentMode(...) D11_OR_SDL(WindowSupportsGPUPresentMode, __VA_ARGS__)
#define SDL_SetGPUSwapchainParameters(...) D11_OR_SDL(SetGPUSwapchainParameters, __VA_ARGS__)
#define SDL_WaitAndAcquireGPUSwapchainTexture(...) D11_OR_SDL(WaitAndAcquireGPUSwapchainTexture, __VA_ARGS__)
#endif
#endif
