# Port Renderer / Platform HAL Spike (P23)

## Summary & Goal
Ticket **P23** defines a narrow renderer and hardware abstraction layer (HAL) interface separating the ~35 flib draw and render entry points from backend windowing and graphics hardware. This architecture allows:
1. Native desktop targets across macOS, Linux, and Windows.
2. Direct sharing of Capcom flib draw logic with a PSP homebrew target (`sceGu` backend, P18/P20).
3. First-class resolution upscaling (integer & fractional scaling factor: native 640x448/224, 1080p, 4K) without architectural rewrites.
4. Extensible render plugin and texture enhancement pipelines (P26).

## Evaluation: SDL3 GPU vs bgfx vs OpenGL

| Criteria | SDL3 GPU (`SDL_GPUDevice`) | bgfx | Modern OpenGL / GLES |
|---|---|---|---|
| **macOS Native API** | Metal (direct first-class driver) | Metal / Vulkan (MoltenVK) | Deprecated (OpenGL 4.1 max, unmaintained) |
| **Windows Native API** | Direct3D 12 & Direct3D 11 | D3D11 / D3D12 / Vulkan | OpenGL driver varies (AMD/Intel quirks) |
| **Linux Native API** | Vulkan | Vulkan / OpenGL | GLX / EGL / Mesa |
| **Embedded / PSP compatibility** | Needs translation / custom backend | Complex C++ runtime, heavy for PSP | Fixed-function / GLES2 mapping |
| **Dependency Footprint** | Single cohesive C library (`libSDL3`) | Complex C++ build, submodule heavy | Varies (requires GLEW/glad, SDL/GLFW) |
| **Shading Pipeline** | SPIR-V / MSL / DXIL cross-compiled | Custom shader compiler (`shaderc`) | GLSL text strings |

### Spike Finding & Decision
- **Chosen Desktop Backend: SDL3 GPU (`PORT_BACKEND_SDL3_GPU`)**
  - **Evidence:** Tested live on host macOS arm64. `SDL_CreateGPUDevice` successfully initialised the native **Metal** driver (`SDL_GetGPUDeviceDriver` returned `metal` with full validation enabled).
  - Cohesive design: Using SDL3 for windowing, event polling, audio streaming, and GPU rendering eliminates mismatched third-party windowing/graphics wrappers.
  - Unlike raw OpenGL (which is frozen at 4.1 and deprecated on macOS), SDL3 GPU maps to Metal on macOS, Vulkan on Linux, and D3D12/D3D11 on Windows.
- **PSP Strategy (`PORT_BACKEND_PSP_GU`):**
  - The narrow HAL (`PortHalRenderer`) defined in `port/include/port_hal.h` does not tie the engine to SDL3 GPU data structures.
  - On PSP, `PortHalRenderer` maps primitive draw calls (`draw_sprite_textured`, `draw_tri_textured`, `draw_triangles`) directly into PSP `sceGu` display lists (`GU_SPRITES`, `GU_TRIANGLES`) without any desktop GPU library overhead.

## Architecture & Surface Covered
Defined in `port/include/port_hal.h` and implemented in `port/shims/host_hal.c`:
- **Render Scale:** Configurable `render_scale` float parameter (e.g. 1.0 = native, 2.0 = 2x, 4.0 = 4K) queryable and dynamic.
- **Lifecycle & Frame Control:** `init`, `shutdown`, `begin_frame`, `end_frame`, `clear`, `flip`, `present_frame`.
- **Texture Management:** `texture_upload`, `texture_unload`, `texture_bind`.
- **Render States & Blend:** `set_render_state`, `set_alpha_blend`, `set_test`.
- **Primitives:** `draw_sprite_flat` (`flps0D00`), `draw_sprite_textured` (`flps0F00`), `draw_tri_textured` (`flps0600`), and multi-vertex clay/model batches (`draw_triangles`).
- **Software Reference:** The default HAL renderer routes cleanly into existing `host_render.c`, `host_draw.c`, and `port_framebuffer()`, ensuring full backwards compatibility and test harness support.
