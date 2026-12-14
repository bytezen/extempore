#include "xtmwebgpu-textures.h"

/* --- 2D texture creation --- */

WGPUTexture xtm_wgpu_create_texture_2d(
    WGPUDevice device,
    uint32_t width,
    uint32_t height,
    uint32_t format,
    uint64_t usage
) {
    WGPUTextureDescriptor desc = {
        .usage = (WGPUTextureUsage)usage,
        .dimension = WGPUTextureDimension_2D,
        .size = {
            .width = width,
            .height = height,
            .depthOrArrayLayers = 1,
        },
        .format = (WGPUTextureFormat)format,
        .mipLevelCount = 1,
        .sampleCount = 1,
    };

    return wgpuDeviceCreateTexture(device, &desc);
}

/* --- 2D texture upload --- */

void xtm_wgpu_write_texture_2d(
    WGPUQueue queue,
    WGPUTexture texture,
    const void* data,
    size_t data_size,
    uint32_t width,
    uint32_t height,
    uint32_t bytes_per_row
) {
    WGPUTexelCopyTextureInfo destination = {
        .texture = texture,
        .mipLevel = 0,
        .origin = {0, 0, 0},
        .aspect = WGPUTextureAspect_All,
    };

    WGPUTexelCopyBufferLayout layout = {
        .offset = 0,
        .bytesPerRow = bytes_per_row,
        .rowsPerImage = height,
    };

    WGPUExtent3D size = {
        .width = width,
        .height = height,
        .depthOrArrayLayers = 1,
    };

    wgpuQueueWriteTexture(
        queue,
        &destination,
        data,
        data_size,
        &layout,
        &size
    );
}

/* --- sampler creation --- */

WGPUSampler xtm_wgpu_create_sampler(
    WGPUDevice device,
    uint32_t filter
) {
    WGPUSamplerDescriptor desc = {
        .addressModeU = WGPUAddressMode_ClampToEdge,
        .addressModeV = WGPUAddressMode_ClampToEdge,
        .addressModeW = WGPUAddressMode_ClampToEdge,
        .magFilter = (WGPUFilterMode)filter,
        .minFilter = (WGPUFilterMode)filter,
        .mipmapFilter = WGPUMipmapFilterMode_Nearest,
        .lodMinClamp = 0.0f,
        .lodMaxClamp = 0.0f,
        .compare = WGPUCompareFunction_Undefined,
        .maxAnisotropy = 1,
    };

    return wgpuDeviceCreateSampler(device, &desc);
}

/* --- texture and sampler bind group --- */

WGPUBindGroup xtm_wgpu_create_texture_bind_group(
    WGPUDevice device,
    WGPUBindGroupLayout layout,
    WGPUTextureView view,
    WGPUSampler sampler
) {
    WGPUBindGroupEntry entries[2] = {
        {
            .binding = 0,
            .textureView = view,
        },
        {
            .binding = 1,
            .sampler = sampler,
        },
    };

    WGPUBindGroupDescriptor desc = {
        .layout = layout,
        .entryCount = 2,
        .entries = entries,
    };

    return wgpuDeviceCreateBindGroup(device, &desc);
}
