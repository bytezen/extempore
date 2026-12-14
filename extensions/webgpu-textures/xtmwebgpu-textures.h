
#ifndef XTMWEBGPU_TEXTURES_H
#define XTMWEBGPU_TEXTURES_H

#include <webgpu/webgpu.h>

#ifdef _WIN32
#define XTMWGPU_EXPORT __declspec(dllexport)
#else
#define XTMWGPU_EXPORT __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Create a 2D texture. */
XTMWGPU_EXPORT WGPUTexture xtm_wgpu_create_texture_2d(
    WGPUDevice device,
    uint32_t width,
    uint32_t height,
    uint32_t format,
    uint64_t usage
);

/* Upload pixel data to a 2D texture. */
XTMWGPU_EXPORT void xtm_wgpu_write_texture_2d(
    WGPUQueue queue,
    WGPUTexture texture,
    const void* data,
    size_t data_size,
    uint32_t width,
    uint32_t height,
    uint32_t bytes_per_row
);

/* Create a texture sampler. */
XTMWGPU_EXPORT WGPUSampler xtm_wgpu_create_sampler(
    WGPUDevice device,
    uint32_t filter
);

/* Bind a texture view and sampler to a shader. */
XTMWGPU_EXPORT WGPUBindGroup xtm_wgpu_create_texture_bind_group(
    WGPUDevice device,
    WGPUBindGroupLayout layout,
    WGPUTextureView view,
    WGPUSampler sampler
);

#ifdef __cplusplus
}
#endif

#endif

