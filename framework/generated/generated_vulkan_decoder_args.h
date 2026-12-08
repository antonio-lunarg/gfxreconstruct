/*
** Copyright (c) 2018-2023 Valve Corporation
** Copyright (c) 2018-2026 LunarG, Inc.
** Copyright (c) 2023 Advanced Micro Devices, Inc.
**
** Permission is hereby granted, free of charge, to any person obtaining a
** copy of this software and associated documentation files (the "Software"),
** to deal in the Software without restriction, including without limitation
** the rights to use, copy, modify, merge, publish, distribute, sublicense,
** and/or sell copies of the Software, and to permit persons to whom the
** Software is furnished to do so, subject to the following conditions:
**
** The above copyright notice and this permission notice shall be included in
** all copies or substantial portions of the Software.
**
** THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
** IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
** FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
** AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
** LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
** FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
** DEALINGS IN THE SOFTWARE.
*/

/*
** This file is generated from the Khronos Vulkan XML API Registry.
**
*/

#ifndef  GFXRECON_GENERATED_VULKAN_DECODER_ARGS_H
#define  GFXRECON_GENERATED_VULKAN_DECODER_ARGS_H

#include "decode/custom_vulkan_struct_decoders.h"
#include "decode/decode_allocator.h"
#include "decode/handle_pointer_decoder.h"
#include "decode/pointer_decoder.h"
#include "decode/string_array_decoder.h"
#include "decode/string_decoder.h"
#include "decode/struct_pointer_decoder.h"
#include "decode/vulkan_pnext_node.h"
#include "format/format.h"
#include "generated/generated_vulkan_struct_decoders.h"
#include "util/defines.h"
#include "util/monotonic_allocator.h"

#include "vulkan/vulkan.h"
#include "vk_video/vulkan_video_codec_h264std.h"
#include "vk_video/vulkan_video_codec_h264std_decode.h"
#include "vk_video/vulkan_video_codec_h264std_encode.h"
#include "vk_video/vulkan_video_codec_h265std.h"
#include "vk_video/vulkan_video_codec_h265std_decode.h"
#include "vk_video/vulkan_video_codec_h265std_encode.h"
#include "vk_video/vulkan_video_codecs_common.h"

#include <span>
#include <tuple>

#ifdef WIN32
#ifdef CreateEvent
#undef CreateEvent
#endif
#ifdef CreateSemaphore
#undef CreateSemaphore
#endif
#endif

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)
GFXRECON_BEGIN_NAMESPACE(args)

struct CreateInstance
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    StructPointerDecoder<Decoded_VkInstanceCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkInstance> pInstance;

    auto GetTuple() const { return std::tie(result, pCreateInfo, pAllocator, pInstance); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateInstance& args);


struct DestroyInstance
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(instance, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyInstance& args);


struct EnumeratePhysicalDevices
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    PointerDecoder<uint32_t> pPhysicalDeviceCount;
    HandlePointerDecoder<VkPhysicalDevice> pPhysicalDevices;

    auto GetTuple() const { return std::tie(result, instance, pPhysicalDeviceCount, pPhysicalDevices); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, EnumeratePhysicalDevices& args);


struct GetPhysicalDeviceFeatures
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceFeatures> pFeatures;

    auto GetTuple() const { return std::tie(physicalDevice, pFeatures); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceFeatures& args);


struct GetPhysicalDeviceFormatProperties
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    VkFormat format;
    StructPointerDecoder<Decoded_VkFormatProperties> pFormatProperties;

    auto GetTuple() const { return std::tie(physicalDevice, format, pFormatProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceFormatProperties& args);


struct GetPhysicalDeviceImageFormatProperties
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    VkFormat format;
    VkImageType type;
    VkImageTiling tiling;
    VkImageUsageFlags usage;
    VkImageCreateFlags flags;
    StructPointerDecoder<Decoded_VkImageFormatProperties> pImageFormatProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, format, type, tiling, usage, flags, pImageFormatProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceImageFormatProperties& args);


struct GetPhysicalDeviceProperties
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceProperties> pProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceProperties& args);


struct GetPhysicalDeviceQueueFamilyProperties
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pQueueFamilyPropertyCount;
    StructPointerDecoder<Decoded_VkQueueFamilyProperties> pQueueFamilyProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pQueueFamilyPropertyCount, pQueueFamilyProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceQueueFamilyProperties& args);


struct GetPhysicalDeviceMemoryProperties
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceMemoryProperties> pMemoryProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pMemoryProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceMemoryProperties& args);


struct CreateDevice
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkDeviceCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDevice> pDevice;

    auto GetTuple() const { return std::tie(result, physicalDevice, pCreateInfo, pAllocator, pDevice); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateDevice& args);


struct DestroyDevice
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyDevice& args);


struct GetDeviceQueue
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    uint32_t queueFamilyIndex;
    uint32_t queueIndex;
    HandlePointerDecoder<VkQueue> pQueue;

    auto GetTuple() const { return std::tie(device, queueFamilyIndex, queueIndex, pQueue); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceQueue& args);


struct QueueSubmit
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId queue;
    uint32_t submitCount;
    StructPointerDecoder<Decoded_VkSubmitInfo> pSubmits;
    format::HandleId fence;

    auto GetTuple() const { return std::tie(result, queue, submitCount, pSubmits, fence); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, QueueSubmit& args);


struct QueueWaitIdle
{
    VkResult result;
    format::HandleId queue;

    auto GetTuple() const { return std::tie(result, queue); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, QueueWaitIdle& args);


struct DeviceWaitIdle
{
    VkResult result;
    format::HandleId device;

    auto GetTuple() const { return std::tie(result, device); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DeviceWaitIdle& args);


struct AllocateMemory
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryAllocateInfo> pAllocateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDeviceMemory> pMemory;

    auto GetTuple() const { return std::tie(result, device, pAllocateInfo, pAllocator, pMemory); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, AllocateMemory& args);


struct FreeMemory
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId memory;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, memory, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, FreeMemory& args);


struct MapMemory
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId memory;
    VkDeviceSize offset;
    VkDeviceSize size;
    VkMemoryMapFlags flags;
    PointerDecoder<uint64_t, void*> ppData;

    auto GetTuple() const { return std::tie(result, device, memory, offset, size, flags, ppData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, MapMemory& args);


struct UnmapMemory
{
    format::HandleId device;
    format::HandleId memory;

    auto GetTuple() const { return std::tie(device, memory); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, UnmapMemory& args);


struct FlushMappedMemoryRanges
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t memoryRangeCount;
    StructPointerDecoder<Decoded_VkMappedMemoryRange> pMemoryRanges;

    auto GetTuple() const { return std::tie(result, device, memoryRangeCount, pMemoryRanges); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, FlushMappedMemoryRanges& args);


struct InvalidateMappedMemoryRanges
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t memoryRangeCount;
    StructPointerDecoder<Decoded_VkMappedMemoryRange> pMemoryRanges;

    auto GetTuple() const { return std::tie(result, device, memoryRangeCount, pMemoryRanges); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, InvalidateMappedMemoryRanges& args);


struct GetDeviceMemoryCommitment
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId memory;
    PointerDecoder<VkDeviceSize> pCommittedMemoryInBytes;

    auto GetTuple() const { return std::tie(device, memory, pCommittedMemoryInBytes); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceMemoryCommitment& args);


struct BindBufferMemory
{
    VkResult result;
    format::HandleId device;
    format::HandleId buffer;
    format::HandleId memory;
    VkDeviceSize memoryOffset;

    auto GetTuple() const { return std::tie(result, device, buffer, memory, memoryOffset); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, BindBufferMemory& args);


struct BindImageMemory
{
    VkResult result;
    format::HandleId device;
    format::HandleId image;
    format::HandleId memory;
    VkDeviceSize memoryOffset;

    auto GetTuple() const { return std::tie(result, device, image, memory, memoryOffset); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, BindImageMemory& args);


struct GetBufferMemoryRequirements
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId buffer;
    StructPointerDecoder<Decoded_VkMemoryRequirements> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, buffer, pMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetBufferMemoryRequirements& args);


struct GetImageMemoryRequirements
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId image;
    StructPointerDecoder<Decoded_VkMemoryRequirements> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, image, pMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetImageMemoryRequirements& args);


struct GetImageSparseMemoryRequirements
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId image;
    PointerDecoder<uint32_t> pSparseMemoryRequirementCount;
    StructPointerDecoder<Decoded_VkSparseImageMemoryRequirements> pSparseMemoryRequirements;

    auto GetTuple() const { return std::tie(device, image, pSparseMemoryRequirementCount, pSparseMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetImageSparseMemoryRequirements& args);


struct GetPhysicalDeviceSparseImageFormatProperties
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    VkFormat format;
    VkImageType type;
    VkSampleCountFlagBits samples;
    VkImageUsageFlags usage;
    VkImageTiling tiling;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkSparseImageFormatProperties> pProperties;

    auto GetTuple() const { return std::tie(physicalDevice, format, type, samples, usage, tiling, pPropertyCount, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceSparseImageFormatProperties& args);


struct QueueBindSparse
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId queue;
    uint32_t bindInfoCount;
    StructPointerDecoder<Decoded_VkBindSparseInfo> pBindInfo;
    format::HandleId fence;

    auto GetTuple() const { return std::tie(result, queue, bindInfoCount, pBindInfo, fence); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, QueueBindSparse& args);


struct CreateFence
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkFenceCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkFence> pFence;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pFence); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateFence& args);


struct DestroyFence
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId fence;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, fence, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyFence& args);


struct ResetFences
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t fenceCount;
    HandlePointerDecoder<VkFence> pFences;

    auto GetTuple() const { return std::tie(result, device, fenceCount, pFences); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ResetFences& args);


struct GetFenceStatus
{
    VkResult result;
    format::HandleId device;
    format::HandleId fence;

    auto GetTuple() const { return std::tie(result, device, fence); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetFenceStatus& args);


struct WaitForFences
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t fenceCount;
    HandlePointerDecoder<VkFence> pFences;
    VkBool32 waitAll;
    uint64_t timeout;

    auto GetTuple() const { return std::tie(result, device, fenceCount, pFences, waitAll, timeout); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, WaitForFences& args);


struct CreateSemaphore
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSemaphoreCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSemaphore> pSemaphore;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pSemaphore); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateSemaphore& args);


struct DestroySemaphore
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId semaphore;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, semaphore, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroySemaphore& args);


struct CreateQueryPool
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkQueryPoolCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkQueryPool> pQueryPool;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pQueryPool); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateQueryPool& args);


struct DestroyQueryPool
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId queryPool;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, queryPool, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyQueryPool& args);


struct GetQueryPoolResults
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId queryPool;
    uint32_t firstQuery;
    uint32_t queryCount;
    size_t dataSize;
    PointerDecoder<uint8_t> pData;
    VkDeviceSize stride;
    VkQueryResultFlags flags;

    auto GetTuple() const { return std::tie(result, device, queryPool, firstQuery, queryCount, dataSize, pData, stride, flags); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetQueryPoolResults& args);


struct CreateBuffer
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkBufferCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkBuffer> pBuffer;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pBuffer); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateBuffer& args);


struct DestroyBuffer
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId buffer;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, buffer, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyBuffer& args);


struct CreateImage
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImageCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkImage> pImage;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pImage); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateImage& args);


struct DestroyImage
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId image;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, image, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyImage& args);


struct GetImageSubresourceLayout
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId image;
    StructPointerDecoder<Decoded_VkImageSubresource> pSubresource;
    StructPointerDecoder<Decoded_VkSubresourceLayout> pLayout;

    auto GetTuple() const { return std::tie(device, image, pSubresource, pLayout); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetImageSubresourceLayout& args);


struct CreateImageView
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImageViewCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkImageView> pView;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pView); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateImageView& args);


struct DestroyImageView
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId imageView;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, imageView, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyImageView& args);


struct CreateCommandPool
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkCommandPoolCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkCommandPool> pCommandPool;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pCommandPool); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateCommandPool& args);


struct DestroyCommandPool
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId commandPool;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, commandPool, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyCommandPool& args);


struct ResetCommandPool
{
    VkResult result;
    format::HandleId device;
    format::HandleId commandPool;
    VkCommandPoolResetFlags flags;

    auto GetTuple() const { return std::tie(result, device, commandPool, flags); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ResetCommandPool& args);


struct AllocateCommandBuffers
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkCommandBufferAllocateInfo> pAllocateInfo;
    HandlePointerDecoder<VkCommandBuffer> pCommandBuffers;

    auto GetTuple() const { return std::tie(result, device, pAllocateInfo, pCommandBuffers); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, AllocateCommandBuffers& args);


struct FreeCommandBuffers
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId commandPool;
    uint32_t commandBufferCount;
    HandlePointerDecoder<VkCommandBuffer> pCommandBuffers;

    auto GetTuple() const { return std::tie(device, commandPool, commandBufferCount, pCommandBuffers); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, FreeCommandBuffers& args);


struct BeginCommandBuffer
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCommandBufferBeginInfo> pBeginInfo;

    auto GetTuple() const { return std::tie(result, commandBuffer, pBeginInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, BeginCommandBuffer& args);


struct EndCommandBuffer
{
    VkResult result;
    format::HandleId commandBuffer;

    auto GetTuple() const { return std::tie(result, commandBuffer); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, EndCommandBuffer& args);


struct ResetCommandBuffer
{
    VkResult result;
    format::HandleId commandBuffer;
    VkCommandBufferResetFlags flags;

    auto GetTuple() const { return std::tie(result, commandBuffer, flags); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ResetCommandBuffer& args);


struct CmdCopyBuffer
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId srcBuffer;
    format::HandleId dstBuffer;
    uint32_t regionCount;
    StructPointerDecoder<Decoded_VkBufferCopy> pRegions;

    auto GetTuple() const { return std::tie(commandBuffer, srcBuffer, dstBuffer, regionCount, pRegions); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyBuffer& args);


struct CmdCopyImage
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId srcImage;
    VkImageLayout srcImageLayout;
    format::HandleId dstImage;
    VkImageLayout dstImageLayout;
    uint32_t regionCount;
    StructPointerDecoder<Decoded_VkImageCopy> pRegions;

    auto GetTuple() const { return std::tie(commandBuffer, srcImage, srcImageLayout, dstImage, dstImageLayout, regionCount, pRegions); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyImage& args);


struct CmdCopyBufferToImage
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId srcBuffer;
    format::HandleId dstImage;
    VkImageLayout dstImageLayout;
    uint32_t regionCount;
    StructPointerDecoder<Decoded_VkBufferImageCopy> pRegions;

    auto GetTuple() const { return std::tie(commandBuffer, srcBuffer, dstImage, dstImageLayout, regionCount, pRegions); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyBufferToImage& args);


struct CmdCopyImageToBuffer
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId srcImage;
    VkImageLayout srcImageLayout;
    format::HandleId dstBuffer;
    uint32_t regionCount;
    StructPointerDecoder<Decoded_VkBufferImageCopy> pRegions;

    auto GetTuple() const { return std::tie(commandBuffer, srcImage, srcImageLayout, dstBuffer, regionCount, pRegions); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyImageToBuffer& args);


struct CmdUpdateBuffer
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId dstBuffer;
    VkDeviceSize dstOffset;
    VkDeviceSize dataSize;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(commandBuffer, dstBuffer, dstOffset, dataSize, pData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdUpdateBuffer& args);


struct CmdFillBuffer
{
    format::HandleId commandBuffer;
    format::HandleId dstBuffer;
    VkDeviceSize dstOffset;
    VkDeviceSize size;
    uint32_t data;

    auto GetTuple() const { return std::tie(commandBuffer, dstBuffer, dstOffset, size, data); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdFillBuffer& args);


struct CmdPipelineBarrier
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkPipelineStageFlags srcStageMask;
    VkPipelineStageFlags dstStageMask;
    VkDependencyFlags dependencyFlags;
    uint32_t memoryBarrierCount;
    StructPointerDecoder<Decoded_VkMemoryBarrier> pMemoryBarriers;
    uint32_t bufferMemoryBarrierCount;
    StructPointerDecoder<Decoded_VkBufferMemoryBarrier> pBufferMemoryBarriers;
    uint32_t imageMemoryBarrierCount;
    StructPointerDecoder<Decoded_VkImageMemoryBarrier> pImageMemoryBarriers;

    auto GetTuple() const { return std::tie(commandBuffer, srcStageMask, dstStageMask, dependencyFlags, memoryBarrierCount, pMemoryBarriers, bufferMemoryBarrierCount, pBufferMemoryBarriers, imageMemoryBarrierCount, pImageMemoryBarriers); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdPipelineBarrier& args);


struct CmdBeginQuery
{
    format::HandleId commandBuffer;
    format::HandleId queryPool;
    uint32_t query;
    VkQueryControlFlags flags;

    auto GetTuple() const { return std::tie(commandBuffer, queryPool, query, flags); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBeginQuery& args);


struct CmdEndQuery
{
    format::HandleId commandBuffer;
    format::HandleId queryPool;
    uint32_t query;

    auto GetTuple() const { return std::tie(commandBuffer, queryPool, query); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdEndQuery& args);


struct CmdResetQueryPool
{
    format::HandleId commandBuffer;
    format::HandleId queryPool;
    uint32_t firstQuery;
    uint32_t queryCount;

    auto GetTuple() const { return std::tie(commandBuffer, queryPool, firstQuery, queryCount); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdResetQueryPool& args);


struct CmdWriteTimestamp
{
    format::HandleId commandBuffer;
    VkPipelineStageFlagBits pipelineStage;
    format::HandleId queryPool;
    uint32_t query;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineStage, queryPool, query); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdWriteTimestamp& args);


struct CmdCopyQueryPoolResults
{
    format::HandleId commandBuffer;
    format::HandleId queryPool;
    uint32_t firstQuery;
    uint32_t queryCount;
    format::HandleId dstBuffer;
    VkDeviceSize dstOffset;
    VkDeviceSize stride;
    VkQueryResultFlags flags;

    auto GetTuple() const { return std::tie(commandBuffer, queryPool, firstQuery, queryCount, dstBuffer, dstOffset, stride, flags); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyQueryPoolResults& args);


struct CmdExecuteCommands
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t commandBufferCount;
    HandlePointerDecoder<VkCommandBuffer> pCommandBuffers;

    auto GetTuple() const { return std::tie(commandBuffer, commandBufferCount, pCommandBuffers); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdExecuteCommands& args);


struct CreateEvent
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkEventCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkEvent> pEvent;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pEvent); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateEvent& args);


struct DestroyEvent
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId event;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, event, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyEvent& args);


struct GetEventStatus
{
    VkResult result;
    format::HandleId device;
    format::HandleId event;

    auto GetTuple() const { return std::tie(result, device, event); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetEventStatus& args);


struct SetEvent
{
    VkResult result;
    format::HandleId device;
    format::HandleId event;

    auto GetTuple() const { return std::tie(result, device, event); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, SetEvent& args);


struct ResetEvent
{
    VkResult result;
    format::HandleId device;
    format::HandleId event;

    auto GetTuple() const { return std::tie(result, device, event); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ResetEvent& args);


struct CreateBufferView
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkBufferViewCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkBufferView> pView;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pView); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateBufferView& args);


struct DestroyBufferView
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId bufferView;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, bufferView, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyBufferView& args);


struct CreateShaderModule
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkShaderModuleCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkShaderModule> pShaderModule;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pShaderModule); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateShaderModule& args);


struct DestroyShaderModule
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId shaderModule;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, shaderModule, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyShaderModule& args);


struct CreatePipelineCache
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPipelineCacheCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkPipelineCache> pPipelineCache;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pPipelineCache); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreatePipelineCache& args);


struct DestroyPipelineCache
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId pipelineCache;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, pipelineCache, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyPipelineCache& args);


struct GetPipelineCacheData
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId pipelineCache;
    PointerDecoder<size_t> pDataSize;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(result, device, pipelineCache, pDataSize, pData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPipelineCacheData& args);


struct MergePipelineCaches
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId dstCache;
    uint32_t srcCacheCount;
    HandlePointerDecoder<VkPipelineCache> pSrcCaches;

    auto GetTuple() const { return std::tie(result, device, dstCache, srcCacheCount, pSrcCaches); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, MergePipelineCaches& args);


struct CreateComputePipelines
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId pipelineCache;
    uint32_t createInfoCount;
    StructPointerDecoder<Decoded_VkComputePipelineCreateInfo> pCreateInfos;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkPipeline> pPipelines;

    auto GetTuple() const { return std::tie(result, device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateComputePipelines& args);


struct DestroyPipeline
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId pipeline;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, pipeline, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyPipeline& args);


struct CreatePipelineLayout
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPipelineLayoutCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkPipelineLayout> pPipelineLayout;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pPipelineLayout); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreatePipelineLayout& args);


struct DestroyPipelineLayout
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId pipelineLayout;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, pipelineLayout, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyPipelineLayout& args);


struct CreateSampler
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSamplerCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSampler> pSampler;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pSampler); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateSampler& args);


struct DestroySampler
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId sampler;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, sampler, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroySampler& args);


struct CreateDescriptorSetLayout
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDescriptorSetLayoutCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDescriptorSetLayout> pSetLayout;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pSetLayout); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateDescriptorSetLayout& args);


struct DestroyDescriptorSetLayout
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId descriptorSetLayout;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, descriptorSetLayout, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyDescriptorSetLayout& args);


struct CreateDescriptorPool
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDescriptorPoolCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDescriptorPool> pDescriptorPool;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pDescriptorPool); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateDescriptorPool& args);


struct DestroyDescriptorPool
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId descriptorPool;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, descriptorPool, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyDescriptorPool& args);


struct ResetDescriptorPool
{
    VkResult result;
    format::HandleId device;
    format::HandleId descriptorPool;
    VkDescriptorPoolResetFlags flags;

    auto GetTuple() const { return std::tie(result, device, descriptorPool, flags); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ResetDescriptorPool& args);


struct AllocateDescriptorSets
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDescriptorSetAllocateInfo> pAllocateInfo;
    HandlePointerDecoder<VkDescriptorSet> pDescriptorSets;

    auto GetTuple() const { return std::tie(result, device, pAllocateInfo, pDescriptorSets); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, AllocateDescriptorSets& args);


struct FreeDescriptorSets
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId descriptorPool;
    uint32_t descriptorSetCount;
    HandlePointerDecoder<VkDescriptorSet> pDescriptorSets;

    auto GetTuple() const { return std::tie(result, device, descriptorPool, descriptorSetCount, pDescriptorSets); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, FreeDescriptorSets& args);


struct UpdateDescriptorSets
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    uint32_t descriptorWriteCount;
    StructPointerDecoder<Decoded_VkWriteDescriptorSet> pDescriptorWrites;
    uint32_t descriptorCopyCount;
    StructPointerDecoder<Decoded_VkCopyDescriptorSet> pDescriptorCopies;

    auto GetTuple() const { return std::tie(device, descriptorWriteCount, pDescriptorWrites, descriptorCopyCount, pDescriptorCopies); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, UpdateDescriptorSets& args);


struct CmdBindPipeline
{
    format::HandleId commandBuffer;
    VkPipelineBindPoint pipelineBindPoint;
    format::HandleId pipeline;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineBindPoint, pipeline); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindPipeline& args);


struct CmdBindDescriptorSets
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkPipelineBindPoint pipelineBindPoint;
    format::HandleId layout;
    uint32_t firstSet;
    uint32_t descriptorSetCount;
    HandlePointerDecoder<VkDescriptorSet> pDescriptorSets;
    uint32_t dynamicOffsetCount;
    PointerDecoder<uint32_t> pDynamicOffsets;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineBindPoint, layout, firstSet, descriptorSetCount, pDescriptorSets, dynamicOffsetCount, pDynamicOffsets); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindDescriptorSets& args);


struct CmdClearColorImage
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId image;
    VkImageLayout imageLayout;
    StructPointerDecoder<Decoded_VkClearColorValue> pColor;
    uint32_t rangeCount;
    StructPointerDecoder<Decoded_VkImageSubresourceRange> pRanges;

    auto GetTuple() const { return std::tie(commandBuffer, image, imageLayout, pColor, rangeCount, pRanges); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdClearColorImage& args);


struct CmdDispatch
{
    format::HandleId commandBuffer;
    uint32_t groupCountX;
    uint32_t groupCountY;
    uint32_t groupCountZ;

    auto GetTuple() const { return std::tie(commandBuffer, groupCountX, groupCountY, groupCountZ); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDispatch& args);


struct CmdDispatchIndirect
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDispatchIndirect& args);


struct CmdSetEvent
{
    format::HandleId commandBuffer;
    format::HandleId event;
    VkPipelineStageFlags stageMask;

    auto GetTuple() const { return std::tie(commandBuffer, event, stageMask); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetEvent& args);


struct CmdResetEvent
{
    format::HandleId commandBuffer;
    format::HandleId event;
    VkPipelineStageFlags stageMask;

    auto GetTuple() const { return std::tie(commandBuffer, event, stageMask); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdResetEvent& args);


struct CmdWaitEvents
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t eventCount;
    HandlePointerDecoder<VkEvent> pEvents;
    VkPipelineStageFlags srcStageMask;
    VkPipelineStageFlags dstStageMask;
    uint32_t memoryBarrierCount;
    StructPointerDecoder<Decoded_VkMemoryBarrier> pMemoryBarriers;
    uint32_t bufferMemoryBarrierCount;
    StructPointerDecoder<Decoded_VkBufferMemoryBarrier> pBufferMemoryBarriers;
    uint32_t imageMemoryBarrierCount;
    StructPointerDecoder<Decoded_VkImageMemoryBarrier> pImageMemoryBarriers;

    auto GetTuple() const { return std::tie(commandBuffer, eventCount, pEvents, srcStageMask, dstStageMask, memoryBarrierCount, pMemoryBarriers, bufferMemoryBarrierCount, pBufferMemoryBarriers, imageMemoryBarrierCount, pImageMemoryBarriers); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdWaitEvents& args);


struct CmdPushConstants
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId layout;
    VkShaderStageFlags stageFlags;
    uint32_t offset;
    uint32_t size;
    PointerDecoder<uint8_t> pValues;

    auto GetTuple() const { return std::tie(commandBuffer, layout, stageFlags, offset, size, pValues); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdPushConstants& args);


struct CreateGraphicsPipelines
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId pipelineCache;
    uint32_t createInfoCount;
    StructPointerDecoder<Decoded_VkGraphicsPipelineCreateInfo> pCreateInfos;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkPipeline> pPipelines;

    auto GetTuple() const { return std::tie(result, device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateGraphicsPipelines& args);


struct CreateFramebuffer
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkFramebufferCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkFramebuffer> pFramebuffer;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pFramebuffer); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateFramebuffer& args);


struct DestroyFramebuffer
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId framebuffer;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, framebuffer, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyFramebuffer& args);


struct CreateRenderPass
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkRenderPassCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkRenderPass> pRenderPass;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pRenderPass); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateRenderPass& args);


struct DestroyRenderPass
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId renderPass;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, renderPass, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyRenderPass& args);


struct GetRenderAreaGranularity
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId renderPass;
    StructPointerDecoder<Decoded_VkExtent2D> pGranularity;

    auto GetTuple() const { return std::tie(device, renderPass, pGranularity); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetRenderAreaGranularity& args);


struct CmdSetViewport
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstViewport;
    uint32_t viewportCount;
    StructPointerDecoder<Decoded_VkViewport> pViewports;

    auto GetTuple() const { return std::tie(commandBuffer, firstViewport, viewportCount, pViewports); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetViewport& args);


struct CmdSetScissor
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstScissor;
    uint32_t scissorCount;
    StructPointerDecoder<Decoded_VkRect2D> pScissors;

    auto GetTuple() const { return std::tie(commandBuffer, firstScissor, scissorCount, pScissors); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetScissor& args);


struct CmdSetLineWidth
{
    format::HandleId commandBuffer;
    float lineWidth;

    auto GetTuple() const { return std::tie(commandBuffer, lineWidth); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetLineWidth& args);


struct CmdSetDepthBias
{
    format::HandleId commandBuffer;
    float depthBiasConstantFactor;
    float depthBiasClamp;
    float depthBiasSlopeFactor;

    auto GetTuple() const { return std::tie(commandBuffer, depthBiasConstantFactor, depthBiasClamp, depthBiasSlopeFactor); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDepthBias& args);


struct CmdSetBlendConstants
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    PointerDecoder<float> blendConstants;

    auto GetTuple() const { return std::tie(commandBuffer, blendConstants); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetBlendConstants& args);


struct CmdSetDepthBounds
{
    format::HandleId commandBuffer;
    float minDepthBounds;
    float maxDepthBounds;

    auto GetTuple() const { return std::tie(commandBuffer, minDepthBounds, maxDepthBounds); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDepthBounds& args);


struct CmdSetStencilCompareMask
{
    format::HandleId commandBuffer;
    VkStencilFaceFlags faceMask;
    uint32_t compareMask;

    auto GetTuple() const { return std::tie(commandBuffer, faceMask, compareMask); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetStencilCompareMask& args);


struct CmdSetStencilWriteMask
{
    format::HandleId commandBuffer;
    VkStencilFaceFlags faceMask;
    uint32_t writeMask;

    auto GetTuple() const { return std::tie(commandBuffer, faceMask, writeMask); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetStencilWriteMask& args);


struct CmdSetStencilReference
{
    format::HandleId commandBuffer;
    VkStencilFaceFlags faceMask;
    uint32_t reference;

    auto GetTuple() const { return std::tie(commandBuffer, faceMask, reference); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetStencilReference& args);


struct CmdBindIndexBuffer
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    VkIndexType indexType;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, indexType); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindIndexBuffer& args);


struct CmdBindVertexBuffers
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstBinding;
    uint32_t bindingCount;
    HandlePointerDecoder<VkBuffer> pBuffers;
    PointerDecoder<VkDeviceSize> pOffsets;

    auto GetTuple() const { return std::tie(commandBuffer, firstBinding, bindingCount, pBuffers, pOffsets); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindVertexBuffers& args);


struct CmdDraw
{
    format::HandleId commandBuffer;
    uint32_t vertexCount;
    uint32_t instanceCount;
    uint32_t firstVertex;
    uint32_t firstInstance;

    auto GetTuple() const { return std::tie(commandBuffer, vertexCount, instanceCount, firstVertex, firstInstance); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDraw& args);


struct CmdDrawIndexed
{
    format::HandleId commandBuffer;
    uint32_t indexCount;
    uint32_t instanceCount;
    uint32_t firstIndex;
    int32_t vertexOffset;
    uint32_t firstInstance;

    auto GetTuple() const { return std::tie(commandBuffer, indexCount, instanceCount, firstIndex, vertexOffset, firstInstance); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawIndexed& args);


struct CmdDrawIndirect
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    uint32_t drawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, drawCount, stride); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawIndirect& args);


struct CmdDrawIndexedIndirect
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    uint32_t drawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, drawCount, stride); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawIndexedIndirect& args);


struct CmdBlitImage
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId srcImage;
    VkImageLayout srcImageLayout;
    format::HandleId dstImage;
    VkImageLayout dstImageLayout;
    uint32_t regionCount;
    StructPointerDecoder<Decoded_VkImageBlit> pRegions;
    VkFilter filter;

    auto GetTuple() const { return std::tie(commandBuffer, srcImage, srcImageLayout, dstImage, dstImageLayout, regionCount, pRegions, filter); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBlitImage& args);


struct CmdClearDepthStencilImage
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId image;
    VkImageLayout imageLayout;
    StructPointerDecoder<Decoded_VkClearDepthStencilValue> pDepthStencil;
    uint32_t rangeCount;
    StructPointerDecoder<Decoded_VkImageSubresourceRange> pRanges;

    auto GetTuple() const { return std::tie(commandBuffer, image, imageLayout, pDepthStencil, rangeCount, pRanges); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdClearDepthStencilImage& args);


struct CmdClearAttachments
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t attachmentCount;
    StructPointerDecoder<Decoded_VkClearAttachment> pAttachments;
    uint32_t rectCount;
    StructPointerDecoder<Decoded_VkClearRect> pRects;

    auto GetTuple() const { return std::tie(commandBuffer, attachmentCount, pAttachments, rectCount, pRects); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdClearAttachments& args);


struct CmdResolveImage
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId srcImage;
    VkImageLayout srcImageLayout;
    format::HandleId dstImage;
    VkImageLayout dstImageLayout;
    uint32_t regionCount;
    StructPointerDecoder<Decoded_VkImageResolve> pRegions;

    auto GetTuple() const { return std::tie(commandBuffer, srcImage, srcImageLayout, dstImage, dstImageLayout, regionCount, pRegions); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdResolveImage& args);


struct CmdBeginRenderPass
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderPassBeginInfo> pRenderPassBegin;
    VkSubpassContents contents;

    auto GetTuple() const { return std::tie(commandBuffer, pRenderPassBegin, contents); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBeginRenderPass& args);


struct CmdNextSubpass
{
    format::HandleId commandBuffer;
    VkSubpassContents contents;

    auto GetTuple() const { return std::tie(commandBuffer, contents); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdNextSubpass& args);


struct CmdEndRenderPass
{
    format::HandleId commandBuffer;

    auto GetTuple() const { return std::tie(commandBuffer); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdEndRenderPass& args);


struct BindBufferMemory2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t bindInfoCount;
    StructPointerDecoder<Decoded_VkBindBufferMemoryInfo> pBindInfos;

    auto GetTuple() const { return std::tie(result, device, bindInfoCount, pBindInfos); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, BindBufferMemory2& args);


struct BindImageMemory2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t bindInfoCount;
    StructPointerDecoder<Decoded_VkBindImageMemoryInfo> pBindInfos;

    auto GetTuple() const { return std::tie(result, device, bindInfoCount, pBindInfos); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, BindImageMemory2& args);


struct GetDeviceGroupPeerMemoryFeatures
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    uint32_t heapIndex;
    uint32_t localDeviceIndex;
    uint32_t remoteDeviceIndex;
    PointerDecoder<VkPeerMemoryFeatureFlags> pPeerMemoryFeatures;

    auto GetTuple() const { return std::tie(device, heapIndex, localDeviceIndex, remoteDeviceIndex, pPeerMemoryFeatures); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceGroupPeerMemoryFeatures& args);


struct CmdSetDeviceMask
{
    format::HandleId commandBuffer;
    uint32_t deviceMask;

    auto GetTuple() const { return std::tie(commandBuffer, deviceMask); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDeviceMask& args);


struct EnumeratePhysicalDeviceGroups
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    PointerDecoder<uint32_t> pPhysicalDeviceGroupCount;
    StructPointerDecoder<Decoded_VkPhysicalDeviceGroupProperties> pPhysicalDeviceGroupProperties;

    auto GetTuple() const { return std::tie(result, instance, pPhysicalDeviceGroupCount, pPhysicalDeviceGroupProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, EnumeratePhysicalDeviceGroups& args);


struct GetImageMemoryRequirements2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImageMemoryRequirementsInfo2> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetImageMemoryRequirements2& args);


struct GetBufferMemoryRequirements2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkBufferMemoryRequirementsInfo2> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetBufferMemoryRequirements2& args);


struct GetImageSparseMemoryRequirements2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImageSparseMemoryRequirementsInfo2> pInfo;
    PointerDecoder<uint32_t> pSparseMemoryRequirementCount;
    StructPointerDecoder<Decoded_VkSparseImageMemoryRequirements2> pSparseMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pSparseMemoryRequirementCount, pSparseMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetImageSparseMemoryRequirements2& args);


struct GetPhysicalDeviceFeatures2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceFeatures2> pFeatures;

    auto GetTuple() const { return std::tie(physicalDevice, pFeatures); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceFeatures2& args);


struct GetPhysicalDeviceProperties2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceProperties2> pProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceProperties2& args);


struct GetPhysicalDeviceFormatProperties2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    VkFormat format;
    StructPointerDecoder<Decoded_VkFormatProperties2> pFormatProperties;

    auto GetTuple() const { return std::tie(physicalDevice, format, pFormatProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceFormatProperties2& args);


struct GetPhysicalDeviceImageFormatProperties2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceImageFormatInfo2> pImageFormatInfo;
    StructPointerDecoder<Decoded_VkImageFormatProperties2> pImageFormatProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pImageFormatInfo, pImageFormatProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceImageFormatProperties2& args);


struct GetPhysicalDeviceQueueFamilyProperties2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pQueueFamilyPropertyCount;
    StructPointerDecoder<Decoded_VkQueueFamilyProperties2> pQueueFamilyProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pQueueFamilyPropertyCount, pQueueFamilyProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceQueueFamilyProperties2& args);


struct GetPhysicalDeviceMemoryProperties2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceMemoryProperties2> pMemoryProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pMemoryProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceMemoryProperties2& args);


struct GetPhysicalDeviceSparseImageFormatProperties2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceSparseImageFormatInfo2> pFormatInfo;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkSparseImageFormatProperties2> pProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pFormatInfo, pPropertyCount, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceSparseImageFormatProperties2& args);


struct TrimCommandPool
{
    format::HandleId device;
    format::HandleId commandPool;
    VkCommandPoolTrimFlags flags;

    auto GetTuple() const { return std::tie(device, commandPool, flags); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, TrimCommandPool& args);


struct GetDeviceQueue2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceQueueInfo2> pQueueInfo;
    HandlePointerDecoder<VkQueue> pQueue;

    auto GetTuple() const { return std::tie(device, pQueueInfo, pQueue); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceQueue2& args);


struct GetPhysicalDeviceExternalBufferProperties
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceExternalBufferInfo> pExternalBufferInfo;
    StructPointerDecoder<Decoded_VkExternalBufferProperties> pExternalBufferProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pExternalBufferInfo, pExternalBufferProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceExternalBufferProperties& args);


struct GetPhysicalDeviceExternalFenceProperties
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceExternalFenceInfo> pExternalFenceInfo;
    StructPointerDecoder<Decoded_VkExternalFenceProperties> pExternalFenceProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pExternalFenceInfo, pExternalFenceProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceExternalFenceProperties& args);


struct GetPhysicalDeviceExternalSemaphoreProperties
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceExternalSemaphoreInfo> pExternalSemaphoreInfo;
    StructPointerDecoder<Decoded_VkExternalSemaphoreProperties> pExternalSemaphoreProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pExternalSemaphoreInfo, pExternalSemaphoreProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceExternalSemaphoreProperties& args);


struct CmdDispatchBase
{
    format::HandleId commandBuffer;
    uint32_t baseGroupX;
    uint32_t baseGroupY;
    uint32_t baseGroupZ;
    uint32_t groupCountX;
    uint32_t groupCountY;
    uint32_t groupCountZ;

    auto GetTuple() const { return std::tie(commandBuffer, baseGroupX, baseGroupY, baseGroupZ, groupCountX, groupCountY, groupCountZ); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDispatchBase& args);


struct CreateDescriptorUpdateTemplate
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDescriptorUpdateTemplateCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDescriptorUpdateTemplate> pDescriptorUpdateTemplate;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pDescriptorUpdateTemplate); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateDescriptorUpdateTemplate& args);


struct DestroyDescriptorUpdateTemplate
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId descriptorUpdateTemplate;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, descriptorUpdateTemplate, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyDescriptorUpdateTemplate& args);


struct GetDescriptorSetLayoutSupport
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDescriptorSetLayoutCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkDescriptorSetLayoutSupport> pSupport;

    auto GetTuple() const { return std::tie(device, pCreateInfo, pSupport); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDescriptorSetLayoutSupport& args);


struct CreateSamplerYcbcrConversion
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSamplerYcbcrConversionCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSamplerYcbcrConversion> pYcbcrConversion;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pYcbcrConversion); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateSamplerYcbcrConversion& args);


struct DestroySamplerYcbcrConversion
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId ycbcrConversion;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, ycbcrConversion, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroySamplerYcbcrConversion& args);


struct ResetQueryPool
{
    format::HandleId device;
    format::HandleId queryPool;
    uint32_t firstQuery;
    uint32_t queryCount;

    auto GetTuple() const { return std::tie(device, queryPool, firstQuery, queryCount); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ResetQueryPool& args);


struct GetSemaphoreCounterValue
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId semaphore;
    PointerDecoder<uint64_t> pValue;

    auto GetTuple() const { return std::tie(result, device, semaphore, pValue); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetSemaphoreCounterValue& args);


struct WaitSemaphores
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSemaphoreWaitInfo> pWaitInfo;
    uint64_t timeout;

    auto GetTuple() const { return std::tie(result, device, pWaitInfo, timeout); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, WaitSemaphores& args);


struct SignalSemaphore
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSemaphoreSignalInfo> pSignalInfo;

    auto GetTuple() const { return std::tie(result, device, pSignalInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, SignalSemaphore& args);


struct GetBufferDeviceAddress
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkDeviceAddress result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkBufferDeviceAddressInfo> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetBufferDeviceAddress& args);


struct GetBufferOpaqueCaptureAddress
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    uint64_t result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkBufferDeviceAddressInfo> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetBufferOpaqueCaptureAddress& args);


struct GetDeviceMemoryOpaqueCaptureAddress
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    uint64_t result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceMemoryOpaqueCaptureAddressInfo> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceMemoryOpaqueCaptureAddress& args);


struct CmdDrawIndirectCount
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    format::HandleId countBuffer;
    VkDeviceSize countBufferOffset;
    uint32_t maxDrawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawIndirectCount& args);


struct CmdDrawIndexedIndirectCount
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    format::HandleId countBuffer;
    VkDeviceSize countBufferOffset;
    uint32_t maxDrawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawIndexedIndirectCount& args);


struct CreateRenderPass2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkRenderPassCreateInfo2> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkRenderPass> pRenderPass;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pRenderPass); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateRenderPass2& args);


struct CmdBeginRenderPass2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderPassBeginInfo> pRenderPassBegin;
    StructPointerDecoder<Decoded_VkSubpassBeginInfo> pSubpassBeginInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pRenderPassBegin, pSubpassBeginInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBeginRenderPass2& args);


struct CmdNextSubpass2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkSubpassBeginInfo> pSubpassBeginInfo;
    StructPointerDecoder<Decoded_VkSubpassEndInfo> pSubpassEndInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pSubpassBeginInfo, pSubpassEndInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdNextSubpass2& args);


struct CmdEndRenderPass2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkSubpassEndInfo> pSubpassEndInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pSubpassEndInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdEndRenderPass2& args);


struct GetPhysicalDeviceToolProperties
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pToolCount;
    StructPointerDecoder<Decoded_VkPhysicalDeviceToolProperties> pToolProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pToolCount, pToolProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceToolProperties& args);


struct CreatePrivateDataSlot
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPrivateDataSlotCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkPrivateDataSlot> pPrivateDataSlot;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pPrivateDataSlot); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreatePrivateDataSlot& args);


struct DestroyPrivateDataSlot
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId privateDataSlot;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, privateDataSlot, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyPrivateDataSlot& args);


struct SetPrivateData
{
    VkResult result;
    format::HandleId device;
    VkObjectType objectType;
    uint64_t objectHandle;
    format::HandleId privateDataSlot;
    uint64_t data;

    auto GetTuple() const { return std::tie(result, device, objectType, objectHandle, privateDataSlot, data); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, SetPrivateData& args);


struct GetPrivateData
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    VkObjectType objectType;
    uint64_t objectHandle;
    format::HandleId privateDataSlot;
    PointerDecoder<uint64_t> pData;

    auto GetTuple() const { return std::tie(device, objectType, objectHandle, privateDataSlot, pData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPrivateData& args);


struct CmdPipelineBarrier2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDependencyInfo> pDependencyInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pDependencyInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdPipelineBarrier2& args);


struct CmdWriteTimestamp2
{
    format::HandleId commandBuffer;
    VkPipelineStageFlags2 stage;
    format::HandleId queryPool;
    uint32_t query;

    auto GetTuple() const { return std::tie(commandBuffer, stage, queryPool, query); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdWriteTimestamp2& args);


struct QueueSubmit2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId queue;
    uint32_t submitCount;
    StructPointerDecoder<Decoded_VkSubmitInfo2> pSubmits;
    format::HandleId fence;

    auto GetTuple() const { return std::tie(result, queue, submitCount, pSubmits, fence); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, QueueSubmit2& args);


struct CmdCopyBuffer2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyBufferInfo2> pCopyBufferInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyBufferInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyBuffer2& args);


struct CmdCopyImage2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyImageInfo2> pCopyImageInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyImageInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyImage2& args);


struct CmdCopyBufferToImage2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyBufferToImageInfo2> pCopyBufferToImageInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyBufferToImageInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyBufferToImage2& args);


struct CmdCopyImageToBuffer2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyImageToBufferInfo2> pCopyImageToBufferInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyImageToBufferInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyImageToBuffer2& args);


struct GetDeviceBufferMemoryRequirements
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceBufferMemoryRequirements> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceBufferMemoryRequirements& args);


struct GetDeviceImageMemoryRequirements
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceImageMemoryRequirements> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceImageMemoryRequirements& args);


struct GetDeviceImageSparseMemoryRequirements
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceImageMemoryRequirements> pInfo;
    PointerDecoder<uint32_t> pSparseMemoryRequirementCount;
    StructPointerDecoder<Decoded_VkSparseImageMemoryRequirements2> pSparseMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pSparseMemoryRequirementCount, pSparseMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceImageSparseMemoryRequirements& args);


struct CmdSetEvent2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId event;
    StructPointerDecoder<Decoded_VkDependencyInfo> pDependencyInfo;

    auto GetTuple() const { return std::tie(commandBuffer, event, pDependencyInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetEvent2& args);


struct CmdResetEvent2
{
    format::HandleId commandBuffer;
    format::HandleId event;
    VkPipelineStageFlags2 stageMask;

    auto GetTuple() const { return std::tie(commandBuffer, event, stageMask); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdResetEvent2& args);


struct CmdWaitEvents2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t eventCount;
    HandlePointerDecoder<VkEvent> pEvents;
    StructPointerDecoder<Decoded_VkDependencyInfo> pDependencyInfos;

    auto GetTuple() const { return std::tie(commandBuffer, eventCount, pEvents, pDependencyInfos); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdWaitEvents2& args);


struct CmdBlitImage2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkBlitImageInfo2> pBlitImageInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pBlitImageInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBlitImage2& args);


struct CmdResolveImage2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkResolveImageInfo2> pResolveImageInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pResolveImageInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdResolveImage2& args);


struct CmdBeginRendering
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderingInfo> pRenderingInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pRenderingInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBeginRendering& args);


struct CmdEndRendering
{
    format::HandleId commandBuffer;

    auto GetTuple() const { return std::tie(commandBuffer); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdEndRendering& args);


struct CmdSetCullMode
{
    format::HandleId commandBuffer;
    VkCullModeFlags cullMode;

    auto GetTuple() const { return std::tie(commandBuffer, cullMode); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetCullMode& args);


struct CmdSetFrontFace
{
    format::HandleId commandBuffer;
    VkFrontFace frontFace;

    auto GetTuple() const { return std::tie(commandBuffer, frontFace); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetFrontFace& args);


struct CmdSetPrimitiveTopology
{
    format::HandleId commandBuffer;
    VkPrimitiveTopology primitiveTopology;

    auto GetTuple() const { return std::tie(commandBuffer, primitiveTopology); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetPrimitiveTopology& args);


struct CmdSetViewportWithCount
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t viewportCount;
    StructPointerDecoder<Decoded_VkViewport> pViewports;

    auto GetTuple() const { return std::tie(commandBuffer, viewportCount, pViewports); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetViewportWithCount& args);


struct CmdSetScissorWithCount
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t scissorCount;
    StructPointerDecoder<Decoded_VkRect2D> pScissors;

    auto GetTuple() const { return std::tie(commandBuffer, scissorCount, pScissors); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetScissorWithCount& args);


struct CmdBindVertexBuffers2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstBinding;
    uint32_t bindingCount;
    HandlePointerDecoder<VkBuffer> pBuffers;
    PointerDecoder<VkDeviceSize> pOffsets;
    PointerDecoder<VkDeviceSize> pSizes;
    PointerDecoder<VkDeviceSize> pStrides;

    auto GetTuple() const { return std::tie(commandBuffer, firstBinding, bindingCount, pBuffers, pOffsets, pSizes, pStrides); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindVertexBuffers2& args);


struct CmdSetDepthTestEnable
{
    format::HandleId commandBuffer;
    VkBool32 depthTestEnable;

    auto GetTuple() const { return std::tie(commandBuffer, depthTestEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDepthTestEnable& args);


struct CmdSetDepthWriteEnable
{
    format::HandleId commandBuffer;
    VkBool32 depthWriteEnable;

    auto GetTuple() const { return std::tie(commandBuffer, depthWriteEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDepthWriteEnable& args);


struct CmdSetDepthCompareOp
{
    format::HandleId commandBuffer;
    VkCompareOp depthCompareOp;

    auto GetTuple() const { return std::tie(commandBuffer, depthCompareOp); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDepthCompareOp& args);


struct CmdSetDepthBoundsTestEnable
{
    format::HandleId commandBuffer;
    VkBool32 depthBoundsTestEnable;

    auto GetTuple() const { return std::tie(commandBuffer, depthBoundsTestEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDepthBoundsTestEnable& args);


struct CmdSetStencilTestEnable
{
    format::HandleId commandBuffer;
    VkBool32 stencilTestEnable;

    auto GetTuple() const { return std::tie(commandBuffer, stencilTestEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetStencilTestEnable& args);


struct CmdSetStencilOp
{
    format::HandleId commandBuffer;
    VkStencilFaceFlags faceMask;
    VkStencilOp failOp;
    VkStencilOp passOp;
    VkStencilOp depthFailOp;
    VkCompareOp compareOp;

    auto GetTuple() const { return std::tie(commandBuffer, faceMask, failOp, passOp, depthFailOp, compareOp); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetStencilOp& args);


struct CmdSetRasterizerDiscardEnable
{
    format::HandleId commandBuffer;
    VkBool32 rasterizerDiscardEnable;

    auto GetTuple() const { return std::tie(commandBuffer, rasterizerDiscardEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetRasterizerDiscardEnable& args);


struct CmdSetDepthBiasEnable
{
    format::HandleId commandBuffer;
    VkBool32 depthBiasEnable;

    auto GetTuple() const { return std::tie(commandBuffer, depthBiasEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDepthBiasEnable& args);


struct CmdSetPrimitiveRestartEnable
{
    format::HandleId commandBuffer;
    VkBool32 primitiveRestartEnable;

    auto GetTuple() const { return std::tie(commandBuffer, primitiveRestartEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetPrimitiveRestartEnable& args);


struct MapMemory2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryMapInfo> pMemoryMapInfo;
    PointerDecoder<uint64_t, void*> ppData;

    auto GetTuple() const { return std::tie(result, device, pMemoryMapInfo, ppData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, MapMemory2& args);


struct UnmapMemory2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryUnmapInfo> pMemoryUnmapInfo;

    auto GetTuple() const { return std::tie(result, device, pMemoryUnmapInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, UnmapMemory2& args);


struct GetDeviceImageSubresourceLayout
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceImageSubresourceInfo> pInfo;
    StructPointerDecoder<Decoded_VkSubresourceLayout2> pLayout;

    auto GetTuple() const { return std::tie(device, pInfo, pLayout); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceImageSubresourceLayout& args);


struct GetImageSubresourceLayout2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId image;
    StructPointerDecoder<Decoded_VkImageSubresource2> pSubresource;
    StructPointerDecoder<Decoded_VkSubresourceLayout2> pLayout;

    auto GetTuple() const { return std::tie(device, image, pSubresource, pLayout); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetImageSubresourceLayout2& args);


struct CopyMemoryToImage
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkCopyMemoryToImageInfo> pCopyMemoryToImageInfo;

    auto GetTuple() const { return std::tie(result, device, pCopyMemoryToImageInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CopyMemoryToImage& args);


struct CopyImageToMemory
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkCopyImageToMemoryInfo> pCopyImageToMemoryInfo;

    auto GetTuple() const { return std::tie(result, device, pCopyImageToMemoryInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CopyImageToMemory& args);


struct CopyImageToImage
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkCopyImageToImageInfo> pCopyImageToImageInfo;

    auto GetTuple() const { return std::tie(result, device, pCopyImageToImageInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CopyImageToImage& args);


struct TransitionImageLayout
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t transitionCount;
    StructPointerDecoder<Decoded_VkHostImageLayoutTransitionInfo> pTransitions;

    auto GetTuple() const { return std::tie(result, device, transitionCount, pTransitions); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, TransitionImageLayout& args);


struct CmdPushDescriptorSet
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkPipelineBindPoint pipelineBindPoint;
    format::HandleId layout;
    uint32_t set;
    uint32_t descriptorWriteCount;
    StructPointerDecoder<Decoded_VkWriteDescriptorSet> pDescriptorWrites;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineBindPoint, layout, set, descriptorWriteCount, pDescriptorWrites); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdPushDescriptorSet& args);


struct CmdBindDescriptorSets2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkBindDescriptorSetsInfo> pBindDescriptorSetsInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pBindDescriptorSetsInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindDescriptorSets2& args);


struct CmdPushConstants2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkPushConstantsInfo> pPushConstantsInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pPushConstantsInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdPushConstants2& args);


struct CmdPushDescriptorSet2
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkPushDescriptorSetInfo> pPushDescriptorSetInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pPushDescriptorSetInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdPushDescriptorSet2& args);


struct CmdSetLineStipple
{
    format::HandleId commandBuffer;
    uint32_t lineStippleFactor;
    uint16_t lineStipplePattern;

    auto GetTuple() const { return std::tie(commandBuffer, lineStippleFactor, lineStipplePattern); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetLineStipple& args);


struct CmdBindIndexBuffer2
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    VkDeviceSize size;
    VkIndexType indexType;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, size, indexType); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindIndexBuffer2& args);


struct GetRenderingAreaGranularity
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkRenderingAreaInfo> pRenderingAreaInfo;
    StructPointerDecoder<Decoded_VkExtent2D> pGranularity;

    auto GetTuple() const { return std::tie(device, pRenderingAreaInfo, pGranularity); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetRenderingAreaGranularity& args);


struct CmdSetRenderingAttachmentLocations
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderingAttachmentLocationInfo> pLocationInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pLocationInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetRenderingAttachmentLocations& args);


struct CmdSetRenderingInputAttachmentIndices
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderingInputAttachmentIndexInfo> pInputAttachmentIndexInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInputAttachmentIndexInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetRenderingInputAttachmentIndices& args);


struct DestroySurfaceKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId instance;
    format::HandleId surface;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(instance, surface, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroySurfaceKHR& args);


struct GetPhysicalDeviceSurfaceSupportKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    format::HandleId surface;
    PointerDecoder<VkBool32> pSupported;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, surface, pSupported); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceSurfaceSupportKHR& args);


struct GetPhysicalDeviceSurfaceCapabilitiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId surface;
    StructPointerDecoder<Decoded_VkSurfaceCapabilitiesKHR> pSurfaceCapabilities;

    auto GetTuple() const { return std::tie(result, physicalDevice, surface, pSurfaceCapabilities); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceSurfaceCapabilitiesKHR& args);


struct GetPhysicalDeviceSurfaceFormatsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId surface;
    PointerDecoder<uint32_t> pSurfaceFormatCount;
    StructPointerDecoder<Decoded_VkSurfaceFormatKHR> pSurfaceFormats;

    auto GetTuple() const { return std::tie(result, physicalDevice, surface, pSurfaceFormatCount, pSurfaceFormats); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceSurfaceFormatsKHR& args);


struct GetPhysicalDeviceSurfacePresentModesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId surface;
    PointerDecoder<uint32_t> pPresentModeCount;
    PointerDecoder<VkPresentModeKHR> pPresentModes;

    auto GetTuple() const { return std::tie(result, physicalDevice, surface, pPresentModeCount, pPresentModes); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceSurfacePresentModesKHR& args);


struct CreateSwapchainKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSwapchainCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSwapchainKHR> pSwapchain;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pSwapchain); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateSwapchainKHR& args);


struct DestroySwapchainKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId swapchain;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, swapchain, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroySwapchainKHR& args);


struct GetSwapchainImagesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    PointerDecoder<uint32_t> pSwapchainImageCount;
    HandlePointerDecoder<VkImage> pSwapchainImages;

    auto GetTuple() const { return std::tie(result, device, swapchain, pSwapchainImageCount, pSwapchainImages); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetSwapchainImagesKHR& args);


struct AcquireNextImageKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    uint64_t timeout;
    format::HandleId semaphore;
    format::HandleId fence;
    PointerDecoder<uint32_t> pImageIndex;

    auto GetTuple() const { return std::tie(result, device, swapchain, timeout, semaphore, fence, pImageIndex); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, AcquireNextImageKHR& args);


struct QueuePresentKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId queue;
    StructPointerDecoder<Decoded_VkPresentInfoKHR> pPresentInfo;

    auto GetTuple() const { return std::tie(result, queue, pPresentInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, QueuePresentKHR& args);


struct GetDeviceGroupPresentCapabilitiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceGroupPresentCapabilitiesKHR> pDeviceGroupPresentCapabilities;

    auto GetTuple() const { return std::tie(result, device, pDeviceGroupPresentCapabilities); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceGroupPresentCapabilitiesKHR& args);


struct GetDeviceGroupSurfacePresentModesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId surface;
    PointerDecoder<VkDeviceGroupPresentModeFlagsKHR> pModes;

    auto GetTuple() const { return std::tie(result, device, surface, pModes); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceGroupSurfacePresentModesKHR& args);


struct GetPhysicalDevicePresentRectanglesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId surface;
    PointerDecoder<uint32_t> pRectCount;
    StructPointerDecoder<Decoded_VkRect2D> pRects;

    auto GetTuple() const { return std::tie(result, physicalDevice, surface, pRectCount, pRects); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDevicePresentRectanglesKHR& args);


struct AcquireNextImage2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAcquireNextImageInfoKHR> pAcquireInfo;
    PointerDecoder<uint32_t> pImageIndex;

    auto GetTuple() const { return std::tie(result, device, pAcquireInfo, pImageIndex); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, AcquireNextImage2KHR& args);


struct GetPhysicalDeviceDisplayPropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkDisplayPropertiesKHR> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pPropertyCount, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceDisplayPropertiesKHR& args);


struct GetPhysicalDeviceDisplayPlanePropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkDisplayPlanePropertiesKHR> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pPropertyCount, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceDisplayPlanePropertiesKHR& args);


struct GetDisplayPlaneSupportedDisplaysKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    uint32_t planeIndex;
    PointerDecoder<uint32_t> pDisplayCount;
    HandlePointerDecoder<VkDisplayKHR> pDisplays;

    auto GetTuple() const { return std::tie(result, physicalDevice, planeIndex, pDisplayCount, pDisplays); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDisplayPlaneSupportedDisplaysKHR& args);


struct GetDisplayModePropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId display;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkDisplayModePropertiesKHR> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, display, pPropertyCount, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDisplayModePropertiesKHR& args);


struct CreateDisplayModeKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId display;
    StructPointerDecoder<Decoded_VkDisplayModeCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDisplayModeKHR> pMode;

    auto GetTuple() const { return std::tie(result, physicalDevice, display, pCreateInfo, pAllocator, pMode); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateDisplayModeKHR& args);


struct GetDisplayPlaneCapabilitiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId mode;
    uint32_t planeIndex;
    StructPointerDecoder<Decoded_VkDisplayPlaneCapabilitiesKHR> pCapabilities;

    auto GetTuple() const { return std::tie(result, physicalDevice, mode, planeIndex, pCapabilities); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDisplayPlaneCapabilitiesKHR& args);


struct CreateDisplayPlaneSurfaceKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkDisplaySurfaceCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateDisplayPlaneSurfaceKHR& args);


struct CreateSharedSwapchainsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t swapchainCount;
    StructPointerDecoder<Decoded_VkSwapchainCreateInfoKHR> pCreateInfos;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSwapchainKHR> pSwapchains;

    auto GetTuple() const { return std::tie(result, device, swapchainCount, pCreateInfos, pAllocator, pSwapchains); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateSharedSwapchainsKHR& args);


struct CreateXlibSurfaceKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkXlibSurfaceCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateXlibSurfaceKHR& args);


struct GetPhysicalDeviceXlibPresentationSupportKHR
{
    VkBool32 result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    uint64_t dpy;
    size_t visualID;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, dpy, visualID); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceXlibPresentationSupportKHR& args);


struct CreateXcbSurfaceKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkXcbSurfaceCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateXcbSurfaceKHR& args);


struct GetPhysicalDeviceXcbPresentationSupportKHR
{
    VkBool32 result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    uint64_t connection;
    uint32_t visual_id;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, connection, visual_id); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceXcbPresentationSupportKHR& args);


struct CreateWaylandSurfaceKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkWaylandSurfaceCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateWaylandSurfaceKHR& args);


struct GetPhysicalDeviceWaylandPresentationSupportKHR
{
    VkBool32 result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    uint64_t display;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, display); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceWaylandPresentationSupportKHR& args);


struct CreateAndroidSurfaceKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkAndroidSurfaceCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateAndroidSurfaceKHR& args);


struct CreateWin32SurfaceKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkWin32SurfaceCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateWin32SurfaceKHR& args);


struct GetPhysicalDeviceWin32PresentationSupportKHR
{
    VkBool32 result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceWin32PresentationSupportKHR& args);


struct GetPhysicalDeviceVideoCapabilitiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkVideoProfileInfoKHR> pVideoProfile;
    StructPointerDecoder<Decoded_VkVideoCapabilitiesKHR> pCapabilities;

    auto GetTuple() const { return std::tie(result, physicalDevice, pVideoProfile, pCapabilities); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceVideoCapabilitiesKHR& args);


struct GetPhysicalDeviceVideoFormatPropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceVideoFormatInfoKHR> pVideoFormatInfo;
    PointerDecoder<uint32_t> pVideoFormatPropertyCount;
    StructPointerDecoder<Decoded_VkVideoFormatPropertiesKHR> pVideoFormatProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pVideoFormatInfo, pVideoFormatPropertyCount, pVideoFormatProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceVideoFormatPropertiesKHR& args);


struct CreateVideoSessionKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkVideoSessionCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkVideoSessionKHR> pVideoSession;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pVideoSession); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateVideoSessionKHR& args);


struct DestroyVideoSessionKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId videoSession;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, videoSession, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyVideoSessionKHR& args);


struct GetVideoSessionMemoryRequirementsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId videoSession;
    PointerDecoder<uint32_t> pMemoryRequirementsCount;
    StructPointerDecoder<Decoded_VkVideoSessionMemoryRequirementsKHR> pMemoryRequirements;

    auto GetTuple() const { return std::tie(result, device, videoSession, pMemoryRequirementsCount, pMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetVideoSessionMemoryRequirementsKHR& args);


struct BindVideoSessionMemoryKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId videoSession;
    uint32_t bindSessionMemoryInfoCount;
    StructPointerDecoder<Decoded_VkBindVideoSessionMemoryInfoKHR> pBindSessionMemoryInfos;

    auto GetTuple() const { return std::tie(result, device, videoSession, bindSessionMemoryInfoCount, pBindSessionMemoryInfos); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, BindVideoSessionMemoryKHR& args);


struct CreateVideoSessionParametersKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkVideoSessionParametersCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkVideoSessionParametersKHR> pVideoSessionParameters;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pVideoSessionParameters); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateVideoSessionParametersKHR& args);


struct UpdateVideoSessionParametersKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId videoSessionParameters;
    StructPointerDecoder<Decoded_VkVideoSessionParametersUpdateInfoKHR> pUpdateInfo;

    auto GetTuple() const { return std::tie(result, device, videoSessionParameters, pUpdateInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, UpdateVideoSessionParametersKHR& args);


struct DestroyVideoSessionParametersKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId videoSessionParameters;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, videoSessionParameters, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyVideoSessionParametersKHR& args);


struct CmdBeginVideoCodingKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkVideoBeginCodingInfoKHR> pBeginInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pBeginInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBeginVideoCodingKHR& args);


struct CmdEndVideoCodingKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkVideoEndCodingInfoKHR> pEndCodingInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pEndCodingInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdEndVideoCodingKHR& args);


struct CmdControlVideoCodingKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkVideoCodingControlInfoKHR> pCodingControlInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCodingControlInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdControlVideoCodingKHR& args);


struct CmdDecodeVideoKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkVideoDecodeInfoKHR> pDecodeInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pDecodeInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDecodeVideoKHR& args);


struct CmdBeginRenderingKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderingInfo> pRenderingInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pRenderingInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBeginRenderingKHR& args);


struct CmdEndRenderingKHR
{
    format::HandleId commandBuffer;

    auto GetTuple() const { return std::tie(commandBuffer); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdEndRenderingKHR& args);


struct GetPhysicalDeviceFeatures2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceFeatures2> pFeatures;

    auto GetTuple() const { return std::tie(physicalDevice, pFeatures); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceFeatures2KHR& args);


struct GetPhysicalDeviceProperties2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceProperties2> pProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceProperties2KHR& args);


struct GetPhysicalDeviceFormatProperties2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    VkFormat format;
    StructPointerDecoder<Decoded_VkFormatProperties2> pFormatProperties;

    auto GetTuple() const { return std::tie(physicalDevice, format, pFormatProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceFormatProperties2KHR& args);


struct GetPhysicalDeviceImageFormatProperties2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceImageFormatInfo2> pImageFormatInfo;
    StructPointerDecoder<Decoded_VkImageFormatProperties2> pImageFormatProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pImageFormatInfo, pImageFormatProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceImageFormatProperties2KHR& args);


struct GetPhysicalDeviceQueueFamilyProperties2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pQueueFamilyPropertyCount;
    StructPointerDecoder<Decoded_VkQueueFamilyProperties2> pQueueFamilyProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pQueueFamilyPropertyCount, pQueueFamilyProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceQueueFamilyProperties2KHR& args);


struct GetPhysicalDeviceMemoryProperties2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceMemoryProperties2> pMemoryProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pMemoryProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceMemoryProperties2KHR& args);


struct GetPhysicalDeviceSparseImageFormatProperties2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceSparseImageFormatInfo2> pFormatInfo;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkSparseImageFormatProperties2> pProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pFormatInfo, pPropertyCount, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceSparseImageFormatProperties2KHR& args);


struct GetDeviceGroupPeerMemoryFeaturesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    uint32_t heapIndex;
    uint32_t localDeviceIndex;
    uint32_t remoteDeviceIndex;
    PointerDecoder<VkPeerMemoryFeatureFlags> pPeerMemoryFeatures;

    auto GetTuple() const { return std::tie(device, heapIndex, localDeviceIndex, remoteDeviceIndex, pPeerMemoryFeatures); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceGroupPeerMemoryFeaturesKHR& args);


struct CmdSetDeviceMaskKHR
{
    format::HandleId commandBuffer;
    uint32_t deviceMask;

    auto GetTuple() const { return std::tie(commandBuffer, deviceMask); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDeviceMaskKHR& args);


struct CmdDispatchBaseKHR
{
    format::HandleId commandBuffer;
    uint32_t baseGroupX;
    uint32_t baseGroupY;
    uint32_t baseGroupZ;
    uint32_t groupCountX;
    uint32_t groupCountY;
    uint32_t groupCountZ;

    auto GetTuple() const { return std::tie(commandBuffer, baseGroupX, baseGroupY, baseGroupZ, groupCountX, groupCountY, groupCountZ); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDispatchBaseKHR& args);


struct TrimCommandPoolKHR
{
    format::HandleId device;
    format::HandleId commandPool;
    VkCommandPoolTrimFlags flags;

    auto GetTuple() const { return std::tie(device, commandPool, flags); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, TrimCommandPoolKHR& args);


struct EnumeratePhysicalDeviceGroupsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    PointerDecoder<uint32_t> pPhysicalDeviceGroupCount;
    StructPointerDecoder<Decoded_VkPhysicalDeviceGroupProperties> pPhysicalDeviceGroupProperties;

    auto GetTuple() const { return std::tie(result, instance, pPhysicalDeviceGroupCount, pPhysicalDeviceGroupProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, EnumeratePhysicalDeviceGroupsKHR& args);


struct GetPhysicalDeviceExternalBufferPropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceExternalBufferInfo> pExternalBufferInfo;
    StructPointerDecoder<Decoded_VkExternalBufferProperties> pExternalBufferProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pExternalBufferInfo, pExternalBufferProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceExternalBufferPropertiesKHR& args);


struct GetMemoryWin32HandleKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryGetWin32HandleInfoKHR> pGetWin32HandleInfo;
    PointerDecoder<uint64_t, void*> pHandle;

    auto GetTuple() const { return std::tie(result, device, pGetWin32HandleInfo, pHandle); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetMemoryWin32HandleKHR& args);


struct GetMemoryWin32HandlePropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    VkExternalMemoryHandleTypeFlagBits handleType;
    uint64_t handle;
    StructPointerDecoder<Decoded_VkMemoryWin32HandlePropertiesKHR> pMemoryWin32HandleProperties;

    auto GetTuple() const { return std::tie(result, device, handleType, handle, pMemoryWin32HandleProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetMemoryWin32HandlePropertiesKHR& args);


struct GetMemoryFdKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryGetFdInfoKHR> pGetFdInfo;
    PointerDecoder<int> pFd;

    auto GetTuple() const { return std::tie(result, device, pGetFdInfo, pFd); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetMemoryFdKHR& args);


struct GetMemoryFdPropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    VkExternalMemoryHandleTypeFlagBits handleType;
    int fd;
    StructPointerDecoder<Decoded_VkMemoryFdPropertiesKHR> pMemoryFdProperties;

    auto GetTuple() const { return std::tie(result, device, handleType, fd, pMemoryFdProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetMemoryFdPropertiesKHR& args);


struct GetPhysicalDeviceExternalSemaphorePropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceExternalSemaphoreInfo> pExternalSemaphoreInfo;
    StructPointerDecoder<Decoded_VkExternalSemaphoreProperties> pExternalSemaphoreProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pExternalSemaphoreInfo, pExternalSemaphoreProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceExternalSemaphorePropertiesKHR& args);


struct ImportSemaphoreWin32HandleKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImportSemaphoreWin32HandleInfoKHR> pImportSemaphoreWin32HandleInfo;

    auto GetTuple() const { return std::tie(result, device, pImportSemaphoreWin32HandleInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ImportSemaphoreWin32HandleKHR& args);


struct GetSemaphoreWin32HandleKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSemaphoreGetWin32HandleInfoKHR> pGetWin32HandleInfo;
    PointerDecoder<uint64_t, void*> pHandle;

    auto GetTuple() const { return std::tie(result, device, pGetWin32HandleInfo, pHandle); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetSemaphoreWin32HandleKHR& args);


struct ImportSemaphoreFdKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImportSemaphoreFdInfoKHR> pImportSemaphoreFdInfo;

    auto GetTuple() const { return std::tie(result, device, pImportSemaphoreFdInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ImportSemaphoreFdKHR& args);


struct GetSemaphoreFdKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSemaphoreGetFdInfoKHR> pGetFdInfo;
    PointerDecoder<int> pFd;

    auto GetTuple() const { return std::tie(result, device, pGetFdInfo, pFd); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetSemaphoreFdKHR& args);


struct CmdPushDescriptorSetKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkPipelineBindPoint pipelineBindPoint;
    format::HandleId layout;
    uint32_t set;
    uint32_t descriptorWriteCount;
    StructPointerDecoder<Decoded_VkWriteDescriptorSet> pDescriptorWrites;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineBindPoint, layout, set, descriptorWriteCount, pDescriptorWrites); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdPushDescriptorSetKHR& args);


struct CreateDescriptorUpdateTemplateKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDescriptorUpdateTemplateCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDescriptorUpdateTemplate> pDescriptorUpdateTemplate;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pDescriptorUpdateTemplate); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateDescriptorUpdateTemplateKHR& args);


struct DestroyDescriptorUpdateTemplateKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId descriptorUpdateTemplate;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, descriptorUpdateTemplate, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyDescriptorUpdateTemplateKHR& args);


struct CreateRenderPass2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkRenderPassCreateInfo2> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkRenderPass> pRenderPass;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pRenderPass); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateRenderPass2KHR& args);


struct CmdBeginRenderPass2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderPassBeginInfo> pRenderPassBegin;
    StructPointerDecoder<Decoded_VkSubpassBeginInfo> pSubpassBeginInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pRenderPassBegin, pSubpassBeginInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBeginRenderPass2KHR& args);


struct CmdNextSubpass2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkSubpassBeginInfo> pSubpassBeginInfo;
    StructPointerDecoder<Decoded_VkSubpassEndInfo> pSubpassEndInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pSubpassBeginInfo, pSubpassEndInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdNextSubpass2KHR& args);


struct CmdEndRenderPass2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkSubpassEndInfo> pSubpassEndInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pSubpassEndInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdEndRenderPass2KHR& args);


struct GetSwapchainStatusKHR
{
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;

    auto GetTuple() const { return std::tie(result, device, swapchain); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetSwapchainStatusKHR& args);


struct GetPhysicalDeviceExternalFencePropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceExternalFenceInfo> pExternalFenceInfo;
    StructPointerDecoder<Decoded_VkExternalFenceProperties> pExternalFenceProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pExternalFenceInfo, pExternalFenceProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceExternalFencePropertiesKHR& args);


struct ImportFenceWin32HandleKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImportFenceWin32HandleInfoKHR> pImportFenceWin32HandleInfo;

    auto GetTuple() const { return std::tie(result, device, pImportFenceWin32HandleInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ImportFenceWin32HandleKHR& args);


struct GetFenceWin32HandleKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkFenceGetWin32HandleInfoKHR> pGetWin32HandleInfo;
    PointerDecoder<uint64_t, void*> pHandle;

    auto GetTuple() const { return std::tie(result, device, pGetWin32HandleInfo, pHandle); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetFenceWin32HandleKHR& args);


struct ImportFenceFdKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImportFenceFdInfoKHR> pImportFenceFdInfo;

    auto GetTuple() const { return std::tie(result, device, pImportFenceFdInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ImportFenceFdKHR& args);


struct GetFenceFdKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkFenceGetFdInfoKHR> pGetFdInfo;
    PointerDecoder<int> pFd;

    auto GetTuple() const { return std::tie(result, device, pGetFdInfo, pFd); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetFenceFdKHR& args);


struct EnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    PointerDecoder<uint32_t> pCounterCount;
    StructPointerDecoder<Decoded_VkPerformanceCounterKHR> pCounters;
    StructPointerDecoder<Decoded_VkPerformanceCounterDescriptionKHR> pCounterDescriptions;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, pCounterCount, pCounters, pCounterDescriptions); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, EnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR& args);


struct GetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkQueryPoolPerformanceCreateInfoKHR> pPerformanceQueryCreateInfo;
    PointerDecoder<uint32_t> pNumPasses;

    auto GetTuple() const { return std::tie(physicalDevice, pPerformanceQueryCreateInfo, pNumPasses); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR& args);


struct AcquireProfilingLockKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAcquireProfilingLockInfoKHR> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, AcquireProfilingLockKHR& args);


struct ReleaseProfilingLockKHR
{
    format::HandleId device;

    auto GetTuple() const { return std::tie(device); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ReleaseProfilingLockKHR& args);


struct GetPhysicalDeviceSurfaceCapabilities2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceSurfaceInfo2KHR> pSurfaceInfo;
    StructPointerDecoder<Decoded_VkSurfaceCapabilities2KHR> pSurfaceCapabilities;

    auto GetTuple() const { return std::tie(result, physicalDevice, pSurfaceInfo, pSurfaceCapabilities); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceSurfaceCapabilities2KHR& args);


struct GetPhysicalDeviceSurfaceFormats2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceSurfaceInfo2KHR> pSurfaceInfo;
    PointerDecoder<uint32_t> pSurfaceFormatCount;
    StructPointerDecoder<Decoded_VkSurfaceFormat2KHR> pSurfaceFormats;

    auto GetTuple() const { return std::tie(result, physicalDevice, pSurfaceInfo, pSurfaceFormatCount, pSurfaceFormats); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceSurfaceFormats2KHR& args);


struct GetPhysicalDeviceDisplayProperties2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkDisplayProperties2KHR> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pPropertyCount, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceDisplayProperties2KHR& args);


struct GetPhysicalDeviceDisplayPlaneProperties2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkDisplayPlaneProperties2KHR> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pPropertyCount, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceDisplayPlaneProperties2KHR& args);


struct GetDisplayModeProperties2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId display;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkDisplayModeProperties2KHR> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, display, pPropertyCount, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDisplayModeProperties2KHR& args);


struct GetDisplayPlaneCapabilities2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkDisplayPlaneInfo2KHR> pDisplayPlaneInfo;
    StructPointerDecoder<Decoded_VkDisplayPlaneCapabilities2KHR> pCapabilities;

    auto GetTuple() const { return std::tie(result, physicalDevice, pDisplayPlaneInfo, pCapabilities); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDisplayPlaneCapabilities2KHR& args);


struct GetImageMemoryRequirements2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImageMemoryRequirementsInfo2> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetImageMemoryRequirements2KHR& args);


struct GetBufferMemoryRequirements2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkBufferMemoryRequirementsInfo2> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetBufferMemoryRequirements2KHR& args);


struct GetImageSparseMemoryRequirements2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImageSparseMemoryRequirementsInfo2> pInfo;
    PointerDecoder<uint32_t> pSparseMemoryRequirementCount;
    StructPointerDecoder<Decoded_VkSparseImageMemoryRequirements2> pSparseMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pSparseMemoryRequirementCount, pSparseMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetImageSparseMemoryRequirements2KHR& args);


struct CreateSamplerYcbcrConversionKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSamplerYcbcrConversionCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSamplerYcbcrConversion> pYcbcrConversion;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pYcbcrConversion); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateSamplerYcbcrConversionKHR& args);


struct DestroySamplerYcbcrConversionKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId ycbcrConversion;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, ycbcrConversion, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroySamplerYcbcrConversionKHR& args);


struct BindBufferMemory2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t bindInfoCount;
    StructPointerDecoder<Decoded_VkBindBufferMemoryInfo> pBindInfos;

    auto GetTuple() const { return std::tie(result, device, bindInfoCount, pBindInfos); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, BindBufferMemory2KHR& args);


struct BindImageMemory2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t bindInfoCount;
    StructPointerDecoder<Decoded_VkBindImageMemoryInfo> pBindInfos;

    auto GetTuple() const { return std::tie(result, device, bindInfoCount, pBindInfos); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, BindImageMemory2KHR& args);


struct GetDescriptorSetLayoutSupportKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDescriptorSetLayoutCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkDescriptorSetLayoutSupport> pSupport;

    auto GetTuple() const { return std::tie(device, pCreateInfo, pSupport); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDescriptorSetLayoutSupportKHR& args);


struct CmdDrawIndirectCountKHR
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    format::HandleId countBuffer;
    VkDeviceSize countBufferOffset;
    uint32_t maxDrawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawIndirectCountKHR& args);


struct CmdDrawIndexedIndirectCountKHR
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    format::HandleId countBuffer;
    VkDeviceSize countBufferOffset;
    uint32_t maxDrawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawIndexedIndirectCountKHR& args);


struct GetSemaphoreCounterValueKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId semaphore;
    PointerDecoder<uint64_t> pValue;

    auto GetTuple() const { return std::tie(result, device, semaphore, pValue); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetSemaphoreCounterValueKHR& args);


struct WaitSemaphoresKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSemaphoreWaitInfo> pWaitInfo;
    uint64_t timeout;

    auto GetTuple() const { return std::tie(result, device, pWaitInfo, timeout); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, WaitSemaphoresKHR& args);


struct SignalSemaphoreKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSemaphoreSignalInfo> pSignalInfo;

    auto GetTuple() const { return std::tie(result, device, pSignalInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, SignalSemaphoreKHR& args);


struct GetPhysicalDeviceFragmentShadingRatesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pFragmentShadingRateCount;
    StructPointerDecoder<Decoded_VkPhysicalDeviceFragmentShadingRateKHR> pFragmentShadingRates;

    auto GetTuple() const { return std::tie(result, physicalDevice, pFragmentShadingRateCount, pFragmentShadingRates); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceFragmentShadingRatesKHR& args);


struct CmdSetFragmentShadingRateKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkExtent2D> pFragmentSize;
    PointerDecoder<VkFragmentShadingRateCombinerOpKHR> combinerOps;

    auto GetTuple() const { return std::tie(commandBuffer, pFragmentSize, combinerOps); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetFragmentShadingRateKHR& args);


struct CmdSetRenderingAttachmentLocationsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderingAttachmentLocationInfo> pLocationInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pLocationInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetRenderingAttachmentLocationsKHR& args);


struct CmdSetRenderingInputAttachmentIndicesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderingInputAttachmentIndexInfo> pInputAttachmentIndexInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInputAttachmentIndexInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetRenderingInputAttachmentIndicesKHR& args);


struct WaitForPresentKHR
{
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    uint64_t presentId;
    uint64_t timeout;

    auto GetTuple() const { return std::tie(result, device, swapchain, presentId, timeout); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, WaitForPresentKHR& args);


struct GetBufferDeviceAddressKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkDeviceAddress result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkBufferDeviceAddressInfo> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetBufferDeviceAddressKHR& args);


struct GetBufferOpaqueCaptureAddressKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    uint64_t result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkBufferDeviceAddressInfo> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetBufferOpaqueCaptureAddressKHR& args);


struct GetDeviceMemoryOpaqueCaptureAddressKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    uint64_t result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceMemoryOpaqueCaptureAddressInfo> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceMemoryOpaqueCaptureAddressKHR& args);


struct CreateDeferredOperationKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDeferredOperationKHR> pDeferredOperation;

    auto GetTuple() const { return std::tie(result, device, pAllocator, pDeferredOperation); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateDeferredOperationKHR& args);


struct DestroyDeferredOperationKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId operation;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, operation, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyDeferredOperationKHR& args);


struct GetDeferredOperationMaxConcurrencyKHR
{
    uint32_t result;
    format::HandleId device;
    format::HandleId operation;

    auto GetTuple() const { return std::tie(result, device, operation); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeferredOperationMaxConcurrencyKHR& args);


struct GetDeferredOperationResultKHR
{
    VkResult result;
    format::HandleId device;
    format::HandleId operation;

    auto GetTuple() const { return std::tie(result, device, operation); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeferredOperationResultKHR& args);


struct GetPipelineExecutablePropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPipelineInfoKHR> pPipelineInfo;
    PointerDecoder<uint32_t> pExecutableCount;
    StructPointerDecoder<Decoded_VkPipelineExecutablePropertiesKHR> pProperties;

    auto GetTuple() const { return std::tie(result, device, pPipelineInfo, pExecutableCount, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPipelineExecutablePropertiesKHR& args);


struct GetPipelineExecutableStatisticsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPipelineExecutableInfoKHR> pExecutableInfo;
    PointerDecoder<uint32_t> pStatisticCount;
    StructPointerDecoder<Decoded_VkPipelineExecutableStatisticKHR> pStatistics;

    auto GetTuple() const { return std::tie(result, device, pExecutableInfo, pStatisticCount, pStatistics); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPipelineExecutableStatisticsKHR& args);


struct GetPipelineExecutableInternalRepresentationsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPipelineExecutableInfoKHR> pExecutableInfo;
    PointerDecoder<uint32_t> pInternalRepresentationCount;
    StructPointerDecoder<Decoded_VkPipelineExecutableInternalRepresentationKHR> pInternalRepresentations;

    auto GetTuple() const { return std::tie(result, device, pExecutableInfo, pInternalRepresentationCount, pInternalRepresentations); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPipelineExecutableInternalRepresentationsKHR& args);


struct MapMemory2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryMapInfo> pMemoryMapInfo;
    PointerDecoder<uint64_t, void*> ppData;

    auto GetTuple() const { return std::tie(result, device, pMemoryMapInfo, ppData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, MapMemory2KHR& args);


struct UnmapMemory2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryUnmapInfo> pMemoryUnmapInfo;

    auto GetTuple() const { return std::tie(result, device, pMemoryUnmapInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, UnmapMemory2KHR& args);


struct GetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceVideoEncodeQualityLevelInfoKHR> pQualityLevelInfo;
    StructPointerDecoder<Decoded_VkVideoEncodeQualityLevelPropertiesKHR> pQualityLevelProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pQualityLevelInfo, pQualityLevelProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR& args);


struct GetEncodedVideoSessionParametersKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkVideoEncodeSessionParametersGetInfoKHR> pVideoSessionParametersInfo;
    StructPointerDecoder<Decoded_VkVideoEncodeSessionParametersFeedbackInfoKHR> pFeedbackInfo;
    PointerDecoder<size_t> pDataSize;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(result, device, pVideoSessionParametersInfo, pFeedbackInfo, pDataSize, pData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetEncodedVideoSessionParametersKHR& args);


struct CmdEncodeVideoKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkVideoEncodeInfoKHR> pEncodeInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pEncodeInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdEncodeVideoKHR& args);


struct CmdSetEvent2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId event;
    StructPointerDecoder<Decoded_VkDependencyInfo> pDependencyInfo;

    auto GetTuple() const { return std::tie(commandBuffer, event, pDependencyInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetEvent2KHR& args);


struct CmdResetEvent2KHR
{
    format::HandleId commandBuffer;
    format::HandleId event;
    VkPipelineStageFlags2 stageMask;

    auto GetTuple() const { return std::tie(commandBuffer, event, stageMask); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdResetEvent2KHR& args);


struct CmdWaitEvents2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t eventCount;
    HandlePointerDecoder<VkEvent> pEvents;
    StructPointerDecoder<Decoded_VkDependencyInfo> pDependencyInfos;

    auto GetTuple() const { return std::tie(commandBuffer, eventCount, pEvents, pDependencyInfos); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdWaitEvents2KHR& args);


struct CmdPipelineBarrier2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDependencyInfo> pDependencyInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pDependencyInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdPipelineBarrier2KHR& args);


struct CmdWriteTimestamp2KHR
{
    format::HandleId commandBuffer;
    VkPipelineStageFlags2 stage;
    format::HandleId queryPool;
    uint32_t query;

    auto GetTuple() const { return std::tie(commandBuffer, stage, queryPool, query); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdWriteTimestamp2KHR& args);


struct QueueSubmit2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId queue;
    uint32_t submitCount;
    StructPointerDecoder<Decoded_VkSubmitInfo2> pSubmits;
    format::HandleId fence;

    auto GetTuple() const { return std::tie(result, queue, submitCount, pSubmits, fence); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, QueueSubmit2KHR& args);


struct CmdBindIndexBuffer3KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkBindIndexBuffer3InfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindIndexBuffer3KHR& args);


struct CmdBindVertexBuffers3KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstBinding;
    uint32_t bindingCount;
    StructPointerDecoder<Decoded_VkBindVertexBuffer3InfoKHR> pBindingInfos;

    auto GetTuple() const { return std::tie(commandBuffer, firstBinding, bindingCount, pBindingInfos); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindVertexBuffers3KHR& args);


struct CmdDrawIndirect2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDrawIndirect2InfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawIndirect2KHR& args);


struct CmdDrawIndexedIndirect2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDrawIndirect2InfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawIndexedIndirect2KHR& args);


struct CmdDispatchIndirect2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDispatchIndirect2InfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDispatchIndirect2KHR& args);


struct CmdCopyMemoryKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyDeviceMemoryInfoKHR> pCopyMemoryInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyMemoryInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyMemoryKHR& args);


struct CmdCopyMemoryToImageKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyDeviceMemoryImageInfoKHR> pCopyMemoryInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyMemoryInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyMemoryToImageKHR& args);


struct CmdCopyImageToMemoryKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyDeviceMemoryImageInfoKHR> pCopyMemoryInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyMemoryInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyImageToMemoryKHR& args);


struct CmdUpdateMemoryKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDeviceAddressRangeKHR> pDstRange;
    VkAddressCommandFlagsKHR dstFlags;
    VkDeviceSize dataSize;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(commandBuffer, pDstRange, dstFlags, dataSize, pData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdUpdateMemoryKHR& args);


struct CmdFillMemoryKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDeviceAddressRangeKHR> pDstRange;
    VkAddressCommandFlagsKHR dstFlags;
    uint32_t data;

    auto GetTuple() const { return std::tie(commandBuffer, pDstRange, dstFlags, data); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdFillMemoryKHR& args);


struct CmdCopyQueryPoolResultsToMemoryKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId queryPool;
    uint32_t firstQuery;
    uint32_t queryCount;
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRangeKHR> pDstRange;
    VkAddressCommandFlagsKHR dstFlags;
    VkQueryResultFlags queryResultFlags;

    auto GetTuple() const { return std::tie(commandBuffer, queryPool, firstQuery, queryCount, pDstRange, dstFlags, queryResultFlags); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyQueryPoolResultsToMemoryKHR& args);


struct CmdDrawIndirectCount2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDrawIndirectCount2InfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawIndirectCount2KHR& args);


struct CmdDrawIndexedIndirectCount2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDrawIndirectCount2InfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawIndexedIndirectCount2KHR& args);


struct CmdBeginConditionalRendering2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkConditionalRenderingBeginInfo2EXT> pConditionalRenderingBegin;

    auto GetTuple() const { return std::tie(commandBuffer, pConditionalRenderingBegin); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBeginConditionalRendering2EXT& args);


struct CmdBindTransformFeedbackBuffers2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstBinding;
    uint32_t bindingCount;
    StructPointerDecoder<Decoded_VkBindTransformFeedbackBuffer2InfoEXT> pBindingInfos;

    auto GetTuple() const { return std::tie(commandBuffer, firstBinding, bindingCount, pBindingInfos); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindTransformFeedbackBuffers2EXT& args);


struct CmdBeginTransformFeedback2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstCounterRange;
    uint32_t counterRangeCount;
    StructPointerDecoder<Decoded_VkBindTransformFeedbackBuffer2InfoEXT> pCounterInfos;

    auto GetTuple() const { return std::tie(commandBuffer, firstCounterRange, counterRangeCount, pCounterInfos); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBeginTransformFeedback2EXT& args);


struct CmdEndTransformFeedback2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstCounterRange;
    uint32_t counterRangeCount;
    StructPointerDecoder<Decoded_VkBindTransformFeedbackBuffer2InfoEXT> pCounterInfos;

    auto GetTuple() const { return std::tie(commandBuffer, firstCounterRange, counterRangeCount, pCounterInfos); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdEndTransformFeedback2EXT& args);


struct CmdDrawIndirectByteCount2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t instanceCount;
    uint32_t firstInstance;
    StructPointerDecoder<Decoded_VkBindTransformFeedbackBuffer2InfoEXT> pCounterInfo;
    uint32_t counterOffset;
    uint32_t vertexStride;

    auto GetTuple() const { return std::tie(commandBuffer, instanceCount, firstInstance, pCounterInfo, counterOffset, vertexStride); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawIndirectByteCount2EXT& args);


struct CmdDrawMeshTasksIndirect2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDrawIndirect2InfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawMeshTasksIndirect2EXT& args);


struct CmdDrawMeshTasksIndirectCount2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDrawIndirectCount2InfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawMeshTasksIndirectCount2EXT& args);


struct CmdWriteMarkerToMemoryAMD
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkMemoryMarkerInfoAMD> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdWriteMarkerToMemoryAMD& args);


struct CreateAccelerationStructure2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAccelerationStructureCreateInfo2KHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkAccelerationStructureKHR> pAccelerationStructure;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pAccelerationStructure); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateAccelerationStructure2KHR& args);


struct CmdCopyBuffer2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyBufferInfo2> pCopyBufferInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyBufferInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyBuffer2KHR& args);


struct CmdCopyImage2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyImageInfo2> pCopyImageInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyImageInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyImage2KHR& args);


struct CmdCopyBufferToImage2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyBufferToImageInfo2> pCopyBufferToImageInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyBufferToImageInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyBufferToImage2KHR& args);


struct CmdCopyImageToBuffer2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyImageToBufferInfo2> pCopyImageToBufferInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyImageToBufferInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyImageToBuffer2KHR& args);


struct CmdBlitImage2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkBlitImageInfo2> pBlitImageInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pBlitImageInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBlitImage2KHR& args);


struct CmdResolveImage2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkResolveImageInfo2> pResolveImageInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pResolveImageInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdResolveImage2KHR& args);


struct CmdTraceRaysIndirect2KHR
{
    format::HandleId commandBuffer;
    VkDeviceAddress indirectDeviceAddress;

    auto GetTuple() const { return std::tie(commandBuffer, indirectDeviceAddress); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdTraceRaysIndirect2KHR& args);


struct GetDeviceBufferMemoryRequirementsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceBufferMemoryRequirements> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceBufferMemoryRequirementsKHR& args);


struct GetDeviceImageMemoryRequirementsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceImageMemoryRequirements> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceImageMemoryRequirementsKHR& args);


struct GetDeviceImageSparseMemoryRequirementsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceImageMemoryRequirements> pInfo;
    PointerDecoder<uint32_t> pSparseMemoryRequirementCount;
    StructPointerDecoder<Decoded_VkSparseImageMemoryRequirements2> pSparseMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pSparseMemoryRequirementCount, pSparseMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceImageSparseMemoryRequirementsKHR& args);


struct CmdBindIndexBuffer2KHR
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    VkDeviceSize size;
    VkIndexType indexType;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, size, indexType); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindIndexBuffer2KHR& args);


struct GetRenderingAreaGranularityKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkRenderingAreaInfo> pRenderingAreaInfo;
    StructPointerDecoder<Decoded_VkExtent2D> pGranularity;

    auto GetTuple() const { return std::tie(device, pRenderingAreaInfo, pGranularity); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetRenderingAreaGranularityKHR& args);


struct GetDeviceImageSubresourceLayoutKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceImageSubresourceInfo> pInfo;
    StructPointerDecoder<Decoded_VkSubresourceLayout2> pLayout;

    auto GetTuple() const { return std::tie(device, pInfo, pLayout); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceImageSubresourceLayoutKHR& args);


struct GetImageSubresourceLayout2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId image;
    StructPointerDecoder<Decoded_VkImageSubresource2> pSubresource;
    StructPointerDecoder<Decoded_VkSubresourceLayout2> pLayout;

    auto GetTuple() const { return std::tie(device, image, pSubresource, pLayout); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetImageSubresourceLayout2KHR& args);


struct WaitForPresent2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    StructPointerDecoder<Decoded_VkPresentWait2InfoKHR> pPresentWait2Info;

    auto GetTuple() const { return std::tie(result, device, swapchain, pPresentWait2Info); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, WaitForPresent2KHR& args);


struct CreatePipelineBinariesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPipelineBinaryCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    StructPointerDecoder<Decoded_VkPipelineBinaryHandlesInfoKHR> pBinaries;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pBinaries); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreatePipelineBinariesKHR& args);


struct DestroyPipelineBinaryKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId pipelineBinary;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, pipelineBinary, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyPipelineBinaryKHR& args);


struct GetPipelineKeyKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPipelineCreateInfoKHR> pPipelineCreateInfo;
    StructPointerDecoder<Decoded_VkPipelineBinaryKeyKHR> pPipelineKey;

    auto GetTuple() const { return std::tie(result, device, pPipelineCreateInfo, pPipelineKey); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPipelineKeyKHR& args);


struct GetPipelineBinaryDataKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPipelineBinaryDataInfoKHR> pInfo;
    StructPointerDecoder<Decoded_VkPipelineBinaryKeyKHR> pPipelineBinaryKey;
    PointerDecoder<size_t> pPipelineBinaryDataSize;
    PointerDecoder<uint8_t> pPipelineBinaryData;

    auto GetTuple() const { return std::tie(result, device, pInfo, pPipelineBinaryKey, pPipelineBinaryDataSize, pPipelineBinaryData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPipelineBinaryDataKHR& args);


struct ReleaseCapturedPipelineDataKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkReleaseCapturedPipelineDataInfoKHR> pInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(result, device, pInfo, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ReleaseCapturedPipelineDataKHR& args);


struct ReleaseSwapchainImagesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkReleaseSwapchainImagesInfoKHR> pReleaseInfo;

    auto GetTuple() const { return std::tie(result, device, pReleaseInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ReleaseSwapchainImagesKHR& args);


struct GetPhysicalDeviceCooperativeMatrixPropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkCooperativeMatrixPropertiesKHR> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pPropertyCount, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceCooperativeMatrixPropertiesKHR& args);


struct CmdSetLineStippleKHR
{
    format::HandleId commandBuffer;
    uint32_t lineStippleFactor;
    uint16_t lineStipplePattern;

    auto GetTuple() const { return std::tie(commandBuffer, lineStippleFactor, lineStipplePattern); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetLineStippleKHR& args);


struct GetPhysicalDeviceCalibrateableTimeDomainsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pTimeDomainCount;
    PointerDecoder<VkTimeDomainKHR> pTimeDomains;

    auto GetTuple() const { return std::tie(result, physicalDevice, pTimeDomainCount, pTimeDomains); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceCalibrateableTimeDomainsKHR& args);


struct GetCalibratedTimestampsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t timestampCount;
    StructPointerDecoder<Decoded_VkCalibratedTimestampInfoKHR> pTimestampInfos;
    PointerDecoder<uint64_t> pTimestamps;
    PointerDecoder<uint64_t> pMaxDeviation;

    auto GetTuple() const { return std::tie(result, device, timestampCount, pTimestampInfos, pTimestamps, pMaxDeviation); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetCalibratedTimestampsKHR& args);


struct CmdBindDescriptorSets2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkBindDescriptorSetsInfo> pBindDescriptorSetsInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pBindDescriptorSetsInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindDescriptorSets2KHR& args);


struct CmdPushConstants2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkPushConstantsInfo> pPushConstantsInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pPushConstantsInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdPushConstants2KHR& args);


struct CmdPushDescriptorSet2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkPushDescriptorSetInfo> pPushDescriptorSetInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pPushDescriptorSetInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdPushDescriptorSet2KHR& args);


struct CmdSetDescriptorBufferOffsets2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkSetDescriptorBufferOffsetsInfoEXT> pSetDescriptorBufferOffsetsInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pSetDescriptorBufferOffsetsInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDescriptorBufferOffsets2EXT& args);


struct CmdBindDescriptorBufferEmbeddedSamplers2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkBindDescriptorBufferEmbeddedSamplersInfoEXT> pBindDescriptorBufferEmbeddedSamplersInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pBindDescriptorBufferEmbeddedSamplersInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindDescriptorBufferEmbeddedSamplers2EXT& args);


struct CmdCopyMemoryIndirectKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyMemoryIndirectInfoKHR> pCopyMemoryIndirectInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyMemoryIndirectInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyMemoryIndirectKHR& args);


struct CmdCopyMemoryToImageIndirectKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyMemoryToImageIndirectInfoKHR> pCopyMemoryToImageIndirectInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyMemoryToImageIndirectInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyMemoryToImageIndirectKHR& args);


struct GetDeviceFaultReportsKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint64_t timeout;
    PointerDecoder<uint32_t> pFaultCounts;
    StructPointerDecoder<Decoded_VkDeviceFaultInfoKHR> pFaultInfo;

    auto GetTuple() const { return std::tie(result, device, timeout, pFaultCounts, pFaultInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceFaultReportsKHR& args);


struct GetDeviceFaultDebugInfoKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceFaultDebugInfoKHR> pDebugInfo;

    auto GetTuple() const { return std::tie(result, device, pDebugInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceFaultDebugInfoKHR& args);


struct CmdEndRendering2KHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderingEndInfoKHR> pRenderingEndInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pRenderingEndInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdEndRendering2KHR& args);


struct FrameBoundaryANDROID
{
    format::HandleId device;
    format::HandleId semaphore;
    format::HandleId image;

    auto GetTuple() const { return std::tie(device, semaphore, image); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, FrameBoundaryANDROID& args);


struct CreateDebugReportCallbackEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkDebugReportCallbackCreateInfoEXT> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDebugReportCallbackEXT> pCallback;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pCallback); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateDebugReportCallbackEXT& args);


struct DestroyDebugReportCallbackEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId instance;
    format::HandleId callback;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(instance, callback, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyDebugReportCallbackEXT& args);


struct DebugReportMessageEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId instance;
    VkDebugReportFlagsEXT flags;
    VkDebugReportObjectTypeEXT objectType;
    uint64_t object;
    size_t location;
    int32_t messageCode;
    StringDecoder pLayerPrefix;
    StringDecoder pMessage;

    auto GetTuple() const { return std::tie(instance, flags, objectType, object, location, messageCode, pLayerPrefix, pMessage); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DebugReportMessageEXT& args);


struct DebugMarkerSetObjectTagEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDebugMarkerObjectTagInfoEXT> pTagInfo;

    auto GetTuple() const { return std::tie(result, device, pTagInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DebugMarkerSetObjectTagEXT& args);


struct DebugMarkerSetObjectNameEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDebugMarkerObjectNameInfoEXT> pNameInfo;

    auto GetTuple() const { return std::tie(result, device, pNameInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DebugMarkerSetObjectNameEXT& args);


struct CmdDebugMarkerBeginEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDebugMarkerMarkerInfoEXT> pMarkerInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pMarkerInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDebugMarkerBeginEXT& args);


struct CmdDebugMarkerEndEXT
{
    format::HandleId commandBuffer;

    auto GetTuple() const { return std::tie(commandBuffer); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDebugMarkerEndEXT& args);


struct CmdDebugMarkerInsertEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDebugMarkerMarkerInfoEXT> pMarkerInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pMarkerInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDebugMarkerInsertEXT& args);


struct CmdBindTransformFeedbackBuffersEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstBinding;
    uint32_t bindingCount;
    HandlePointerDecoder<VkBuffer> pBuffers;
    PointerDecoder<VkDeviceSize> pOffsets;
    PointerDecoder<VkDeviceSize> pSizes;

    auto GetTuple() const { return std::tie(commandBuffer, firstBinding, bindingCount, pBuffers, pOffsets, pSizes); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindTransformFeedbackBuffersEXT& args);


struct CmdBeginTransformFeedbackEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstCounterBuffer;
    uint32_t counterBufferCount;
    HandlePointerDecoder<VkBuffer> pCounterBuffers;
    PointerDecoder<VkDeviceSize> pCounterBufferOffsets;

    auto GetTuple() const { return std::tie(commandBuffer, firstCounterBuffer, counterBufferCount, pCounterBuffers, pCounterBufferOffsets); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBeginTransformFeedbackEXT& args);


struct CmdEndTransformFeedbackEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstCounterBuffer;
    uint32_t counterBufferCount;
    HandlePointerDecoder<VkBuffer> pCounterBuffers;
    PointerDecoder<VkDeviceSize> pCounterBufferOffsets;

    auto GetTuple() const { return std::tie(commandBuffer, firstCounterBuffer, counterBufferCount, pCounterBuffers, pCounterBufferOffsets); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdEndTransformFeedbackEXT& args);


struct CmdBeginQueryIndexedEXT
{
    format::HandleId commandBuffer;
    format::HandleId queryPool;
    uint32_t query;
    VkQueryControlFlags flags;
    uint32_t index;

    auto GetTuple() const { return std::tie(commandBuffer, queryPool, query, flags, index); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBeginQueryIndexedEXT& args);


struct CmdEndQueryIndexedEXT
{
    format::HandleId commandBuffer;
    format::HandleId queryPool;
    uint32_t query;
    uint32_t index;

    auto GetTuple() const { return std::tie(commandBuffer, queryPool, query, index); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdEndQueryIndexedEXT& args);


struct CmdDrawIndirectByteCountEXT
{
    format::HandleId commandBuffer;
    uint32_t instanceCount;
    uint32_t firstInstance;
    format::HandleId counterBuffer;
    VkDeviceSize counterBufferOffset;
    uint32_t counterOffset;
    uint32_t vertexStride;

    auto GetTuple() const { return std::tie(commandBuffer, instanceCount, firstInstance, counterBuffer, counterBufferOffset, counterOffset, vertexStride); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawIndirectByteCountEXT& args);


struct GetImageViewHandleNVX
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    uint32_t result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImageViewHandleInfoNVX> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetImageViewHandleNVX& args);


struct GetImageViewHandle64NVX
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    uint64_t result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImageViewHandleInfoNVX> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetImageViewHandle64NVX& args);


struct GetImageViewAddressNVX
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId imageView;
    StructPointerDecoder<Decoded_VkImageViewAddressPropertiesNVX> pProperties;

    auto GetTuple() const { return std::tie(result, device, imageView, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetImageViewAddressNVX& args);


struct GetDeviceCombinedImageSamplerIndexNVX
{
    uint64_t result;
    format::HandleId device;
    uint64_t imageViewIndex;
    uint64_t samplerIndex;

    auto GetTuple() const { return std::tie(result, device, imageViewIndex, samplerIndex); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceCombinedImageSamplerIndexNVX& args);


struct CmdDrawIndirectCountAMD
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    format::HandleId countBuffer;
    VkDeviceSize countBufferOffset;
    uint32_t maxDrawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawIndirectCountAMD& args);


struct CmdDrawIndexedIndirectCountAMD
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    format::HandleId countBuffer;
    VkDeviceSize countBufferOffset;
    uint32_t maxDrawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawIndexedIndirectCountAMD& args);


struct GetShaderInfoAMD
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId pipeline;
    VkShaderStageFlagBits shaderStage;
    VkShaderInfoTypeAMD infoType;
    PointerDecoder<size_t> pInfoSize;
    PointerDecoder<uint8_t> pInfo;

    auto GetTuple() const { return std::tie(result, device, pipeline, shaderStage, infoType, pInfoSize, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetShaderInfoAMD& args);


struct CreateStreamDescriptorSurfaceGGP
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkStreamDescriptorSurfaceCreateInfoGGP> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateStreamDescriptorSurfaceGGP& args);


struct GetPhysicalDeviceExternalImageFormatPropertiesNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    VkFormat format;
    VkImageType type;
    VkImageTiling tiling;
    VkImageUsageFlags usage;
    VkImageCreateFlags flags;
    VkExternalMemoryHandleTypeFlagsNV externalHandleType;
    StructPointerDecoder<Decoded_VkExternalImageFormatPropertiesNV> pExternalImageFormatProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, format, type, tiling, usage, flags, externalHandleType, pExternalImageFormatProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceExternalImageFormatPropertiesNV& args);


struct GetMemoryWin32HandleNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId memory;
    VkExternalMemoryHandleTypeFlagsNV handleType;
    PointerDecoder<uint64_t, void*> pHandle;

    auto GetTuple() const { return std::tie(result, device, memory, handleType, pHandle); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetMemoryWin32HandleNV& args);


struct CreateViSurfaceNN
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkViSurfaceCreateInfoNN> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateViSurfaceNN& args);


struct CmdBeginConditionalRenderingEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkConditionalRenderingBeginInfoEXT> pConditionalRenderingBegin;

    auto GetTuple() const { return std::tie(commandBuffer, pConditionalRenderingBegin); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBeginConditionalRenderingEXT& args);


struct CmdEndConditionalRenderingEXT
{
    format::HandleId commandBuffer;

    auto GetTuple() const { return std::tie(commandBuffer); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdEndConditionalRenderingEXT& args);


struct CmdSetViewportWScalingNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstViewport;
    uint32_t viewportCount;
    StructPointerDecoder<Decoded_VkViewportWScalingNV> pViewportWScalings;

    auto GetTuple() const { return std::tie(commandBuffer, firstViewport, viewportCount, pViewportWScalings); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetViewportWScalingNV& args);


struct ReleaseDisplayEXT
{
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId display;

    auto GetTuple() const { return std::tie(result, physicalDevice, display); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ReleaseDisplayEXT& args);


struct AcquireXlibDisplayEXT
{
    VkResult result;
    format::HandleId physicalDevice;
    uint64_t dpy;
    format::HandleId display;

    auto GetTuple() const { return std::tie(result, physicalDevice, dpy, display); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, AcquireXlibDisplayEXT& args);


struct GetRandROutputDisplayEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    uint64_t dpy;
    size_t rrOutput;
    HandlePointerDecoder<VkDisplayKHR> pDisplay;

    auto GetTuple() const { return std::tie(result, physicalDevice, dpy, rrOutput, pDisplay); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetRandROutputDisplayEXT& args);


struct GetPhysicalDeviceSurfaceCapabilities2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId surface;
    StructPointerDecoder<Decoded_VkSurfaceCapabilities2EXT> pSurfaceCapabilities;

    auto GetTuple() const { return std::tie(result, physicalDevice, surface, pSurfaceCapabilities); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceSurfaceCapabilities2EXT& args);


struct DisplayPowerControlEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId display;
    StructPointerDecoder<Decoded_VkDisplayPowerInfoEXT> pDisplayPowerInfo;

    auto GetTuple() const { return std::tie(result, device, display, pDisplayPowerInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DisplayPowerControlEXT& args);


struct RegisterDeviceEventEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceEventInfoEXT> pDeviceEventInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkFence> pFence;

    auto GetTuple() const { return std::tie(result, device, pDeviceEventInfo, pAllocator, pFence); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, RegisterDeviceEventEXT& args);


struct RegisterDisplayEventEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId display;
    StructPointerDecoder<Decoded_VkDisplayEventInfoEXT> pDisplayEventInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkFence> pFence;

    auto GetTuple() const { return std::tie(result, device, display, pDisplayEventInfo, pAllocator, pFence); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, RegisterDisplayEventEXT& args);


struct GetSwapchainCounterEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    VkSurfaceCounterFlagBitsEXT counter;
    PointerDecoder<uint64_t> pCounterValue;

    auto GetTuple() const { return std::tie(result, device, swapchain, counter, pCounterValue); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetSwapchainCounterEXT& args);


struct GetRefreshCycleDurationGOOGLE
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    StructPointerDecoder<Decoded_VkRefreshCycleDurationGOOGLE> pDisplayTimingProperties;

    auto GetTuple() const { return std::tie(result, device, swapchain, pDisplayTimingProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetRefreshCycleDurationGOOGLE& args);


struct GetPastPresentationTimingGOOGLE
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    PointerDecoder<uint32_t> pPresentationTimingCount;
    StructPointerDecoder<Decoded_VkPastPresentationTimingGOOGLE> pPresentationTimings;

    auto GetTuple() const { return std::tie(result, device, swapchain, pPresentationTimingCount, pPresentationTimings); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPastPresentationTimingGOOGLE& args);


struct CmdSetDiscardRectangleEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstDiscardRectangle;
    uint32_t discardRectangleCount;
    StructPointerDecoder<Decoded_VkRect2D> pDiscardRectangles;

    auto GetTuple() const { return std::tie(commandBuffer, firstDiscardRectangle, discardRectangleCount, pDiscardRectangles); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDiscardRectangleEXT& args);


struct CmdSetDiscardRectangleEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 discardRectangleEnable;

    auto GetTuple() const { return std::tie(commandBuffer, discardRectangleEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDiscardRectangleEnableEXT& args);


struct CmdSetDiscardRectangleModeEXT
{
    format::HandleId commandBuffer;
    VkDiscardRectangleModeEXT discardRectangleMode;

    auto GetTuple() const { return std::tie(commandBuffer, discardRectangleMode); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDiscardRectangleModeEXT& args);


struct SetHdrMetadataEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    uint32_t swapchainCount;
    HandlePointerDecoder<VkSwapchainKHR> pSwapchains;
    StructPointerDecoder<Decoded_VkHdrMetadataEXT> pMetadata;

    auto GetTuple() const { return std::tie(device, swapchainCount, pSwapchains, pMetadata); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, SetHdrMetadataEXT& args);


struct CreateIOSSurfaceMVK
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkIOSSurfaceCreateInfoMVK> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateIOSSurfaceMVK& args);


struct CreateMacOSSurfaceMVK
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkMacOSSurfaceCreateInfoMVK> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateMacOSSurfaceMVK& args);


struct SetDebugUtilsObjectNameEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDebugUtilsObjectNameInfoEXT> pNameInfo;

    auto GetTuple() const { return std::tie(result, device, pNameInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, SetDebugUtilsObjectNameEXT& args);


struct SetDebugUtilsObjectTagEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDebugUtilsObjectTagInfoEXT> pTagInfo;

    auto GetTuple() const { return std::tie(result, device, pTagInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, SetDebugUtilsObjectTagEXT& args);


struct QueueBeginDebugUtilsLabelEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId queue;
    StructPointerDecoder<Decoded_VkDebugUtilsLabelEXT> pLabelInfo;

    auto GetTuple() const { return std::tie(queue, pLabelInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, QueueBeginDebugUtilsLabelEXT& args);


struct QueueEndDebugUtilsLabelEXT
{
    format::HandleId queue;

    auto GetTuple() const { return std::tie(queue); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, QueueEndDebugUtilsLabelEXT& args);


struct QueueInsertDebugUtilsLabelEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId queue;
    StructPointerDecoder<Decoded_VkDebugUtilsLabelEXT> pLabelInfo;

    auto GetTuple() const { return std::tie(queue, pLabelInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, QueueInsertDebugUtilsLabelEXT& args);


struct CmdBeginDebugUtilsLabelEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDebugUtilsLabelEXT> pLabelInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pLabelInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBeginDebugUtilsLabelEXT& args);


struct CmdEndDebugUtilsLabelEXT
{
    format::HandleId commandBuffer;

    auto GetTuple() const { return std::tie(commandBuffer); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdEndDebugUtilsLabelEXT& args);


struct CmdInsertDebugUtilsLabelEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDebugUtilsLabelEXT> pLabelInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pLabelInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdInsertDebugUtilsLabelEXT& args);


struct CreateDebugUtilsMessengerEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkDebugUtilsMessengerCreateInfoEXT> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDebugUtilsMessengerEXT> pMessenger;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pMessenger); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateDebugUtilsMessengerEXT& args);


struct DestroyDebugUtilsMessengerEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId instance;
    format::HandleId messenger;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(instance, messenger, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyDebugUtilsMessengerEXT& args);


struct SubmitDebugUtilsMessageEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId instance;
    VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity;
    VkDebugUtilsMessageTypeFlagsEXT messageTypes;
    StructPointerDecoder<Decoded_VkDebugUtilsMessengerCallbackDataEXT> pCallbackData;

    auto GetTuple() const { return std::tie(instance, messageSeverity, messageTypes, pCallbackData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, SubmitDebugUtilsMessageEXT& args);


struct GetAndroidHardwareBufferPropertiesANDROID
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint64_t buffer;
    StructPointerDecoder<Decoded_VkAndroidHardwareBufferPropertiesANDROID> pProperties;

    auto GetTuple() const { return std::tie(result, device, buffer, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetAndroidHardwareBufferPropertiesANDROID& args);


struct GetMemoryAndroidHardwareBufferANDROID
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryGetAndroidHardwareBufferInfoANDROID> pInfo;
    PointerDecoder<uint64_t, void*> pBuffer;

    auto GetTuple() const { return std::tie(result, device, pInfo, pBuffer); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetMemoryAndroidHardwareBufferANDROID& args);


struct CreateGpaSessionAMD
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkGpaSessionCreateInfoAMD> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkGpaSessionAMD> pGpaSession;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pGpaSession); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateGpaSessionAMD& args);


struct DestroyGpaSessionAMD
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId gpaSession;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, gpaSession, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyGpaSessionAMD& args);


struct SetGpaDeviceClockModeAMD
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkGpaDeviceClockModeInfoAMD> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, SetGpaDeviceClockModeAMD& args);


struct GetGpaDeviceClockInfoAMD
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkGpaDeviceGetClockInfoAMD> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetGpaDeviceClockInfoAMD& args);


struct CmdBeginGpaSessionAMD
{
    VkResult result;
    format::HandleId commandBuffer;
    format::HandleId gpaSession;

    auto GetTuple() const { return std::tie(result, commandBuffer, gpaSession); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBeginGpaSessionAMD& args);


struct CmdEndGpaSessionAMD
{
    VkResult result;
    format::HandleId commandBuffer;
    format::HandleId gpaSession;

    auto GetTuple() const { return std::tie(result, commandBuffer, gpaSession); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdEndGpaSessionAMD& args);


struct CmdBeginGpaSampleAMD
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId commandBuffer;
    format::HandleId gpaSession;
    StructPointerDecoder<Decoded_VkGpaSampleBeginInfoAMD> pGpaSampleBeginInfo;
    PointerDecoder<uint32_t> pSampleID;

    auto GetTuple() const { return std::tie(result, commandBuffer, gpaSession, pGpaSampleBeginInfo, pSampleID); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBeginGpaSampleAMD& args);


struct CmdEndGpaSampleAMD
{
    format::HandleId commandBuffer;
    format::HandleId gpaSession;
    uint32_t sampleID;

    auto GetTuple() const { return std::tie(commandBuffer, gpaSession, sampleID); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdEndGpaSampleAMD& args);


struct GetGpaSessionStatusAMD
{
    VkResult result;
    format::HandleId device;
    format::HandleId gpaSession;

    auto GetTuple() const { return std::tie(result, device, gpaSession); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetGpaSessionStatusAMD& args);


struct GetGpaSessionResultsAMD
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId gpaSession;
    uint32_t sampleID;
    PointerDecoder<size_t> pSizeInBytes;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(result, device, gpaSession, sampleID, pSizeInBytes, pData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetGpaSessionResultsAMD& args);


struct ResetGpaSessionAMD
{
    VkResult result;
    format::HandleId device;
    format::HandleId gpaSession;

    auto GetTuple() const { return std::tie(result, device, gpaSession); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ResetGpaSessionAMD& args);


struct CmdCopyGpaSessionResultsAMD
{
    format::HandleId commandBuffer;
    format::HandleId gpaSession;

    auto GetTuple() const { return std::tie(commandBuffer, gpaSession); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyGpaSessionResultsAMD& args);


struct WriteSamplerDescriptorsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t samplerCount;
    StructPointerDecoder<Decoded_VkSamplerCreateInfo> pSamplers;
    StructPointerDecoder<Decoded_VkHostAddressRangeEXT> pDescriptors;

    auto GetTuple() const { return std::tie(result, device, samplerCount, pSamplers, pDescriptors); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, WriteSamplerDescriptorsEXT& args);


struct WriteResourceDescriptorsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t resourceCount;
    StructPointerDecoder<Decoded_VkResourceDescriptorInfoEXT> pResources;
    StructPointerDecoder<Decoded_VkHostAddressRangeEXT> pDescriptors;

    auto GetTuple() const { return std::tie(result, device, resourceCount, pResources, pDescriptors); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, WriteResourceDescriptorsEXT& args);


struct CmdBindSamplerHeapEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkBindHeapInfoEXT> pBindInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pBindInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindSamplerHeapEXT& args);


struct CmdBindResourceHeapEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkBindHeapInfoEXT> pBindInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pBindInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindResourceHeapEXT& args);


struct CmdPushDataEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkPushDataInfoEXT> pPushDataInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pPushDataInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdPushDataEXT& args);


struct GetPhysicalDeviceDescriptorSizeEXT
{
    VkDeviceSize result;
    format::HandleId physicalDevice;
    VkDescriptorType descriptorType;

    auto GetTuple() const { return std::tie(result, physicalDevice, descriptorType); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceDescriptorSizeEXT& args);


struct RegisterCustomBorderColorEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSamplerCustomBorderColorCreateInfoEXT> pBorderColor;
    VkBool32 requestIndex;
    PointerDecoder<uint32_t> pIndex;

    auto GetTuple() const { return std::tie(result, device, pBorderColor, requestIndex, pIndex); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, RegisterCustomBorderColorEXT& args);


struct UnregisterCustomBorderColorEXT
{
    format::HandleId device;
    uint32_t index;

    auto GetTuple() const { return std::tie(device, index); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, UnregisterCustomBorderColorEXT& args);


struct CmdSetSampleLocationsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkSampleLocationsInfoEXT> pSampleLocationsInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pSampleLocationsInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetSampleLocationsEXT& args);


struct GetPhysicalDeviceMultisamplePropertiesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    VkSampleCountFlagBits samples;
    StructPointerDecoder<Decoded_VkMultisamplePropertiesEXT> pMultisampleProperties;

    auto GetTuple() const { return std::tie(physicalDevice, samples, pMultisampleProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceMultisamplePropertiesEXT& args);


struct GetImageDrmFormatModifierPropertiesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId image;
    StructPointerDecoder<Decoded_VkImageDrmFormatModifierPropertiesEXT> pProperties;

    auto GetTuple() const { return std::tie(result, device, image, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetImageDrmFormatModifierPropertiesEXT& args);


struct CreateValidationCacheEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkValidationCacheCreateInfoEXT> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkValidationCacheEXT> pValidationCache;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pValidationCache); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateValidationCacheEXT& args);


struct DestroyValidationCacheEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId validationCache;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, validationCache, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyValidationCacheEXT& args);


struct MergeValidationCachesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId dstCache;
    uint32_t srcCacheCount;
    HandlePointerDecoder<VkValidationCacheEXT> pSrcCaches;

    auto GetTuple() const { return std::tie(result, device, dstCache, srcCacheCount, pSrcCaches); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, MergeValidationCachesEXT& args);


struct GetValidationCacheDataEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId validationCache;
    PointerDecoder<size_t> pDataSize;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(result, device, validationCache, pDataSize, pData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetValidationCacheDataEXT& args);


struct CmdBindShadingRateImageNV
{
    format::HandleId commandBuffer;
    format::HandleId imageView;
    VkImageLayout imageLayout;

    auto GetTuple() const { return std::tie(commandBuffer, imageView, imageLayout); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindShadingRateImageNV& args);


struct CmdSetViewportShadingRatePaletteNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstViewport;
    uint32_t viewportCount;
    StructPointerDecoder<Decoded_VkShadingRatePaletteNV> pShadingRatePalettes;

    auto GetTuple() const { return std::tie(commandBuffer, firstViewport, viewportCount, pShadingRatePalettes); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetViewportShadingRatePaletteNV& args);


struct CmdSetCoarseSampleOrderNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkCoarseSampleOrderTypeNV sampleOrderType;
    uint32_t customSampleOrderCount;
    StructPointerDecoder<Decoded_VkCoarseSampleOrderCustomNV> pCustomSampleOrders;

    auto GetTuple() const { return std::tie(commandBuffer, sampleOrderType, customSampleOrderCount, pCustomSampleOrders); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetCoarseSampleOrderNV& args);


struct CreateAccelerationStructureNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAccelerationStructureCreateInfoNV> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkAccelerationStructureNV> pAccelerationStructure;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pAccelerationStructure); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateAccelerationStructureNV& args);


struct DestroyAccelerationStructureNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId accelerationStructure;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, accelerationStructure, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyAccelerationStructureNV& args);


struct GetAccelerationStructureMemoryRequirementsNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAccelerationStructureMemoryRequirementsInfoNV> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetAccelerationStructureMemoryRequirementsNV& args);


struct BindAccelerationStructureMemoryNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t bindInfoCount;
    StructPointerDecoder<Decoded_VkBindAccelerationStructureMemoryInfoNV> pBindInfos;

    auto GetTuple() const { return std::tie(result, device, bindInfoCount, pBindInfos); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, BindAccelerationStructureMemoryNV& args);


struct CmdBuildAccelerationStructureNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkAccelerationStructureInfoNV> pInfo;
    format::HandleId instanceData;
    VkDeviceSize instanceOffset;
    VkBool32 update;
    format::HandleId dst;
    format::HandleId src;
    format::HandleId scratch;
    VkDeviceSize scratchOffset;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo, instanceData, instanceOffset, update, dst, src, scratch, scratchOffset); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBuildAccelerationStructureNV& args);


struct CmdCopyAccelerationStructureNV
{
    format::HandleId commandBuffer;
    format::HandleId dst;
    format::HandleId src;
    VkCopyAccelerationStructureModeKHR mode;

    auto GetTuple() const { return std::tie(commandBuffer, dst, src, mode); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyAccelerationStructureNV& args);


struct CmdTraceRaysNV
{
    format::HandleId commandBuffer;
    format::HandleId raygenShaderBindingTableBuffer;
    VkDeviceSize raygenShaderBindingOffset;
    format::HandleId missShaderBindingTableBuffer;
    VkDeviceSize missShaderBindingOffset;
    VkDeviceSize missShaderBindingStride;
    format::HandleId hitShaderBindingTableBuffer;
    VkDeviceSize hitShaderBindingOffset;
    VkDeviceSize hitShaderBindingStride;
    format::HandleId callableShaderBindingTableBuffer;
    VkDeviceSize callableShaderBindingOffset;
    VkDeviceSize callableShaderBindingStride;
    uint32_t width;
    uint32_t height;
    uint32_t depth;

    auto GetTuple() const { return std::tie(commandBuffer, raygenShaderBindingTableBuffer, raygenShaderBindingOffset, missShaderBindingTableBuffer, missShaderBindingOffset, missShaderBindingStride, hitShaderBindingTableBuffer, hitShaderBindingOffset, hitShaderBindingStride, callableShaderBindingTableBuffer, callableShaderBindingOffset, callableShaderBindingStride, width, height, depth); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdTraceRaysNV& args);


struct CreateRayTracingPipelinesNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId pipelineCache;
    uint32_t createInfoCount;
    StructPointerDecoder<Decoded_VkRayTracingPipelineCreateInfoNV> pCreateInfos;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkPipeline> pPipelines;

    auto GetTuple() const { return std::tie(result, device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateRayTracingPipelinesNV& args);


struct GetRayTracingShaderGroupHandlesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId pipeline;
    uint32_t firstGroup;
    uint32_t groupCount;
    size_t dataSize;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(result, device, pipeline, firstGroup, groupCount, dataSize, pData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetRayTracingShaderGroupHandlesKHR& args);


struct GetRayTracingShaderGroupHandlesNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId pipeline;
    uint32_t firstGroup;
    uint32_t groupCount;
    size_t dataSize;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(result, device, pipeline, firstGroup, groupCount, dataSize, pData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetRayTracingShaderGroupHandlesNV& args);


struct GetAccelerationStructureHandleNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId accelerationStructure;
    size_t dataSize;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(result, device, accelerationStructure, dataSize, pData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetAccelerationStructureHandleNV& args);


struct CmdWriteAccelerationStructuresPropertiesNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t accelerationStructureCount;
    HandlePointerDecoder<VkAccelerationStructureNV> pAccelerationStructures;
    VkQueryType queryType;
    format::HandleId queryPool;
    uint32_t firstQuery;

    auto GetTuple() const { return std::tie(commandBuffer, accelerationStructureCount, pAccelerationStructures, queryType, queryPool, firstQuery); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdWriteAccelerationStructuresPropertiesNV& args);


struct CompileDeferredNV
{
    VkResult result;
    format::HandleId device;
    format::HandleId pipeline;
    uint32_t shader;

    auto GetTuple() const { return std::tie(result, device, pipeline, shader); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CompileDeferredNV& args);


struct GetMemoryHostPointerPropertiesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    VkExternalMemoryHandleTypeFlagBits handleType;
    uint64_t pHostPointer;
    StructPointerDecoder<Decoded_VkMemoryHostPointerPropertiesEXT> pMemoryHostPointerProperties;

    auto GetTuple() const { return std::tie(result, device, handleType, pHostPointer, pMemoryHostPointerProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetMemoryHostPointerPropertiesEXT& args);


struct CmdWriteBufferMarkerAMD
{
    format::HandleId commandBuffer;
    VkPipelineStageFlagBits pipelineStage;
    format::HandleId dstBuffer;
    VkDeviceSize dstOffset;
    uint32_t marker;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineStage, dstBuffer, dstOffset, marker); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdWriteBufferMarkerAMD& args);


struct CmdWriteBufferMarker2AMD
{
    format::HandleId commandBuffer;
    VkPipelineStageFlags2 stage;
    format::HandleId dstBuffer;
    VkDeviceSize dstOffset;
    uint32_t marker;

    auto GetTuple() const { return std::tie(commandBuffer, stage, dstBuffer, dstOffset, marker); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdWriteBufferMarker2AMD& args);


struct GetPhysicalDeviceCalibrateableTimeDomainsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pTimeDomainCount;
    PointerDecoder<VkTimeDomainKHR> pTimeDomains;

    auto GetTuple() const { return std::tie(result, physicalDevice, pTimeDomainCount, pTimeDomains); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceCalibrateableTimeDomainsEXT& args);


struct GetCalibratedTimestampsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t timestampCount;
    StructPointerDecoder<Decoded_VkCalibratedTimestampInfoKHR> pTimestampInfos;
    PointerDecoder<uint64_t> pTimestamps;
    PointerDecoder<uint64_t> pMaxDeviation;

    auto GetTuple() const { return std::tie(result, device, timestampCount, pTimestampInfos, pTimestamps, pMaxDeviation); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetCalibratedTimestampsEXT& args);


struct CmdDrawMeshTasksNV
{
    format::HandleId commandBuffer;
    uint32_t taskCount;
    uint32_t firstTask;

    auto GetTuple() const { return std::tie(commandBuffer, taskCount, firstTask); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawMeshTasksNV& args);


struct CmdDrawMeshTasksIndirectNV
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    uint32_t drawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, drawCount, stride); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawMeshTasksIndirectNV& args);


struct CmdDrawMeshTasksIndirectCountNV
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    format::HandleId countBuffer;
    VkDeviceSize countBufferOffset;
    uint32_t maxDrawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawMeshTasksIndirectCountNV& args);


struct CmdSetExclusiveScissorEnableNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstExclusiveScissor;
    uint32_t exclusiveScissorCount;
    PointerDecoder<VkBool32> pExclusiveScissorEnables;

    auto GetTuple() const { return std::tie(commandBuffer, firstExclusiveScissor, exclusiveScissorCount, pExclusiveScissorEnables); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetExclusiveScissorEnableNV& args);


struct CmdSetExclusiveScissorNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstExclusiveScissor;
    uint32_t exclusiveScissorCount;
    StructPointerDecoder<Decoded_VkRect2D> pExclusiveScissors;

    auto GetTuple() const { return std::tie(commandBuffer, firstExclusiveScissor, exclusiveScissorCount, pExclusiveScissors); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetExclusiveScissorNV& args);


struct CmdSetCheckpointNV
{
    format::HandleId commandBuffer;
    uint64_t pCheckpointMarker;

    auto GetTuple() const { return std::tie(commandBuffer, pCheckpointMarker); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetCheckpointNV& args);


struct GetQueueCheckpointDataNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId queue;
    PointerDecoder<uint32_t> pCheckpointDataCount;
    StructPointerDecoder<Decoded_VkCheckpointDataNV> pCheckpointData;

    auto GetTuple() const { return std::tie(queue, pCheckpointDataCount, pCheckpointData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetQueueCheckpointDataNV& args);


struct GetQueueCheckpointData2NV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId queue;
    PointerDecoder<uint32_t> pCheckpointDataCount;
    StructPointerDecoder<Decoded_VkCheckpointData2NV> pCheckpointData;

    auto GetTuple() const { return std::tie(queue, pCheckpointDataCount, pCheckpointData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetQueueCheckpointData2NV& args);


struct SetSwapchainPresentTimingQueueSizeEXT
{
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    uint32_t size;

    auto GetTuple() const { return std::tie(result, device, swapchain, size); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, SetSwapchainPresentTimingQueueSizeEXT& args);


struct GetSwapchainTimingPropertiesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    StructPointerDecoder<Decoded_VkSwapchainTimingPropertiesEXT> pSwapchainTimingProperties;
    PointerDecoder<uint64_t> pSwapchainTimingPropertiesCounter;

    auto GetTuple() const { return std::tie(result, device, swapchain, pSwapchainTimingProperties, pSwapchainTimingPropertiesCounter); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetSwapchainTimingPropertiesEXT& args);


struct GetSwapchainTimeDomainPropertiesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    StructPointerDecoder<Decoded_VkSwapchainTimeDomainPropertiesEXT> pSwapchainTimeDomainProperties;
    PointerDecoder<uint64_t> pTimeDomainsCounter;

    auto GetTuple() const { return std::tie(result, device, swapchain, pSwapchainTimeDomainProperties, pTimeDomainsCounter); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetSwapchainTimeDomainPropertiesEXT& args);


struct GetPastPresentationTimingEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPastPresentationTimingInfoEXT> pPastPresentationTimingInfo;
    StructPointerDecoder<Decoded_VkPastPresentationTimingPropertiesEXT> pPastPresentationTimingProperties;

    auto GetTuple() const { return std::tie(result, device, pPastPresentationTimingInfo, pPastPresentationTimingProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPastPresentationTimingEXT& args);


struct InitializePerformanceApiINTEL
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkInitializePerformanceApiInfoINTEL> pInitializeInfo;

    auto GetTuple() const { return std::tie(result, device, pInitializeInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, InitializePerformanceApiINTEL& args);


struct UninitializePerformanceApiINTEL
{
    format::HandleId device;

    auto GetTuple() const { return std::tie(device); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, UninitializePerformanceApiINTEL& args);


struct CmdSetPerformanceMarkerINTEL
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkPerformanceMarkerInfoINTEL> pMarkerInfo;

    auto GetTuple() const { return std::tie(result, commandBuffer, pMarkerInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetPerformanceMarkerINTEL& args);


struct CmdSetPerformanceStreamMarkerINTEL
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkPerformanceStreamMarkerInfoINTEL> pMarkerInfo;

    auto GetTuple() const { return std::tie(result, commandBuffer, pMarkerInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetPerformanceStreamMarkerINTEL& args);


struct CmdSetPerformanceOverrideINTEL
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkPerformanceOverrideInfoINTEL> pOverrideInfo;

    auto GetTuple() const { return std::tie(result, commandBuffer, pOverrideInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetPerformanceOverrideINTEL& args);


struct AcquirePerformanceConfigurationINTEL
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPerformanceConfigurationAcquireInfoINTEL> pAcquireInfo;
    HandlePointerDecoder<VkPerformanceConfigurationINTEL> pConfiguration;

    auto GetTuple() const { return std::tie(result, device, pAcquireInfo, pConfiguration); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, AcquirePerformanceConfigurationINTEL& args);


struct ReleasePerformanceConfigurationINTEL
{
    VkResult result;
    format::HandleId device;
    format::HandleId configuration;

    auto GetTuple() const { return std::tie(result, device, configuration); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ReleasePerformanceConfigurationINTEL& args);


struct QueueSetPerformanceConfigurationINTEL
{
    VkResult result;
    format::HandleId queue;
    format::HandleId configuration;

    auto GetTuple() const { return std::tie(result, queue, configuration); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, QueueSetPerformanceConfigurationINTEL& args);


struct GetPerformanceParameterINTEL
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    VkPerformanceParameterTypeINTEL parameter;
    StructPointerDecoder<Decoded_VkPerformanceValueINTEL> pValue;

    auto GetTuple() const { return std::tie(result, device, parameter, pValue); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPerformanceParameterINTEL& args);


struct SetLocalDimmingAMD
{
    format::HandleId device;
    format::HandleId swapChain;
    VkBool32 localDimmingEnable;

    auto GetTuple() const { return std::tie(device, swapChain, localDimmingEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, SetLocalDimmingAMD& args);


struct CreateImagePipeSurfaceFUCHSIA
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkImagePipeSurfaceCreateInfoFUCHSIA> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateImagePipeSurfaceFUCHSIA& args);


struct CreateMetalSurfaceEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkMetalSurfaceCreateInfoEXT> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateMetalSurfaceEXT& args);


struct GetBufferDeviceAddressEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkDeviceAddress result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkBufferDeviceAddressInfo> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetBufferDeviceAddressEXT& args);


struct GetPhysicalDeviceToolPropertiesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pToolCount;
    StructPointerDecoder<Decoded_VkPhysicalDeviceToolProperties> pToolProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pToolCount, pToolProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceToolPropertiesEXT& args);


struct GetPhysicalDeviceCooperativeMatrixPropertiesNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkCooperativeMatrixPropertiesNV> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pPropertyCount, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceCooperativeMatrixPropertiesNV& args);


struct GetPhysicalDeviceSupportedFramebufferMixedSamplesCombinationsNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pCombinationCount;
    StructPointerDecoder<Decoded_VkFramebufferMixedSamplesCombinationNV> pCombinations;

    auto GetTuple() const { return std::tie(result, physicalDevice, pCombinationCount, pCombinations); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceSupportedFramebufferMixedSamplesCombinationsNV& args);


struct GetPhysicalDeviceSurfacePresentModes2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceSurfaceInfo2KHR> pSurfaceInfo;
    PointerDecoder<uint32_t> pPresentModeCount;
    PointerDecoder<VkPresentModeKHR> pPresentModes;

    auto GetTuple() const { return std::tie(result, physicalDevice, pSurfaceInfo, pPresentModeCount, pPresentModes); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceSurfacePresentModes2EXT& args);


struct AcquireFullScreenExclusiveModeEXT
{
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;

    auto GetTuple() const { return std::tie(result, device, swapchain); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, AcquireFullScreenExclusiveModeEXT& args);


struct ReleaseFullScreenExclusiveModeEXT
{
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;

    auto GetTuple() const { return std::tie(result, device, swapchain); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ReleaseFullScreenExclusiveModeEXT& args);


struct GetDeviceGroupSurfacePresentModes2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPhysicalDeviceSurfaceInfo2KHR> pSurfaceInfo;
    PointerDecoder<VkDeviceGroupPresentModeFlagsKHR> pModes;

    auto GetTuple() const { return std::tie(result, device, pSurfaceInfo, pModes); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceGroupSurfacePresentModes2EXT& args);


struct CreateHeadlessSurfaceEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkHeadlessSurfaceCreateInfoEXT> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateHeadlessSurfaceEXT& args);


struct CmdSetLineStippleEXT
{
    format::HandleId commandBuffer;
    uint32_t lineStippleFactor;
    uint16_t lineStipplePattern;

    auto GetTuple() const { return std::tie(commandBuffer, lineStippleFactor, lineStipplePattern); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetLineStippleEXT& args);


struct ResetQueryPoolEXT
{
    format::HandleId device;
    format::HandleId queryPool;
    uint32_t firstQuery;
    uint32_t queryCount;

    auto GetTuple() const { return std::tie(device, queryPool, firstQuery, queryCount); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ResetQueryPoolEXT& args);


struct CmdSetCullModeEXT
{
    format::HandleId commandBuffer;
    VkCullModeFlags cullMode;

    auto GetTuple() const { return std::tie(commandBuffer, cullMode); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetCullModeEXT& args);


struct CmdSetFrontFaceEXT
{
    format::HandleId commandBuffer;
    VkFrontFace frontFace;

    auto GetTuple() const { return std::tie(commandBuffer, frontFace); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetFrontFaceEXT& args);


struct CmdSetPrimitiveTopologyEXT
{
    format::HandleId commandBuffer;
    VkPrimitiveTopology primitiveTopology;

    auto GetTuple() const { return std::tie(commandBuffer, primitiveTopology); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetPrimitiveTopologyEXT& args);


struct CmdSetViewportWithCountEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t viewportCount;
    StructPointerDecoder<Decoded_VkViewport> pViewports;

    auto GetTuple() const { return std::tie(commandBuffer, viewportCount, pViewports); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetViewportWithCountEXT& args);


struct CmdSetScissorWithCountEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t scissorCount;
    StructPointerDecoder<Decoded_VkRect2D> pScissors;

    auto GetTuple() const { return std::tie(commandBuffer, scissorCount, pScissors); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetScissorWithCountEXT& args);


struct CmdBindVertexBuffers2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstBinding;
    uint32_t bindingCount;
    HandlePointerDecoder<VkBuffer> pBuffers;
    PointerDecoder<VkDeviceSize> pOffsets;
    PointerDecoder<VkDeviceSize> pSizes;
    PointerDecoder<VkDeviceSize> pStrides;

    auto GetTuple() const { return std::tie(commandBuffer, firstBinding, bindingCount, pBuffers, pOffsets, pSizes, pStrides); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindVertexBuffers2EXT& args);


struct CmdSetDepthTestEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 depthTestEnable;

    auto GetTuple() const { return std::tie(commandBuffer, depthTestEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDepthTestEnableEXT& args);


struct CmdSetDepthWriteEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 depthWriteEnable;

    auto GetTuple() const { return std::tie(commandBuffer, depthWriteEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDepthWriteEnableEXT& args);


struct CmdSetDepthCompareOpEXT
{
    format::HandleId commandBuffer;
    VkCompareOp depthCompareOp;

    auto GetTuple() const { return std::tie(commandBuffer, depthCompareOp); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDepthCompareOpEXT& args);


struct CmdSetDepthBoundsTestEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 depthBoundsTestEnable;

    auto GetTuple() const { return std::tie(commandBuffer, depthBoundsTestEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDepthBoundsTestEnableEXT& args);


struct CmdSetStencilTestEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 stencilTestEnable;

    auto GetTuple() const { return std::tie(commandBuffer, stencilTestEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetStencilTestEnableEXT& args);


struct CmdSetStencilOpEXT
{
    format::HandleId commandBuffer;
    VkStencilFaceFlags faceMask;
    VkStencilOp failOp;
    VkStencilOp passOp;
    VkStencilOp depthFailOp;
    VkCompareOp compareOp;

    auto GetTuple() const { return std::tie(commandBuffer, faceMask, failOp, passOp, depthFailOp, compareOp); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetStencilOpEXT& args);


struct CopyMemoryToImageEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkCopyMemoryToImageInfo> pCopyMemoryToImageInfo;

    auto GetTuple() const { return std::tie(result, device, pCopyMemoryToImageInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CopyMemoryToImageEXT& args);


struct CopyImageToMemoryEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkCopyImageToMemoryInfo> pCopyImageToMemoryInfo;

    auto GetTuple() const { return std::tie(result, device, pCopyImageToMemoryInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CopyImageToMemoryEXT& args);


struct CopyImageToImageEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkCopyImageToImageInfo> pCopyImageToImageInfo;

    auto GetTuple() const { return std::tie(result, device, pCopyImageToImageInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CopyImageToImageEXT& args);


struct TransitionImageLayoutEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t transitionCount;
    StructPointerDecoder<Decoded_VkHostImageLayoutTransitionInfo> pTransitions;

    auto GetTuple() const { return std::tie(result, device, transitionCount, pTransitions); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, TransitionImageLayoutEXT& args);


struct GetImageSubresourceLayout2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId image;
    StructPointerDecoder<Decoded_VkImageSubresource2> pSubresource;
    StructPointerDecoder<Decoded_VkSubresourceLayout2> pLayout;

    auto GetTuple() const { return std::tie(device, image, pSubresource, pLayout); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetImageSubresourceLayout2EXT& args);


struct ReleaseSwapchainImagesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkReleaseSwapchainImagesInfoKHR> pReleaseInfo;

    auto GetTuple() const { return std::tie(result, device, pReleaseInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ReleaseSwapchainImagesEXT& args);


struct GetGeneratedCommandsMemoryRequirementsNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkGeneratedCommandsMemoryRequirementsInfoNV> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetGeneratedCommandsMemoryRequirementsNV& args);


struct CmdPreprocessGeneratedCommandsNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkGeneratedCommandsInfoNV> pGeneratedCommandsInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pGeneratedCommandsInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdPreprocessGeneratedCommandsNV& args);


struct CmdExecuteGeneratedCommandsNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkBool32 isPreprocessed;
    StructPointerDecoder<Decoded_VkGeneratedCommandsInfoNV> pGeneratedCommandsInfo;

    auto GetTuple() const { return std::tie(commandBuffer, isPreprocessed, pGeneratedCommandsInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdExecuteGeneratedCommandsNV& args);


struct CmdBindPipelineShaderGroupNV
{
    format::HandleId commandBuffer;
    VkPipelineBindPoint pipelineBindPoint;
    format::HandleId pipeline;
    uint32_t groupIndex;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineBindPoint, pipeline, groupIndex); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindPipelineShaderGroupNV& args);


struct CreateIndirectCommandsLayoutNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkIndirectCommandsLayoutCreateInfoNV> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkIndirectCommandsLayoutNV> pIndirectCommandsLayout;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pIndirectCommandsLayout); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateIndirectCommandsLayoutNV& args);


struct DestroyIndirectCommandsLayoutNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId indirectCommandsLayout;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, indirectCommandsLayout, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyIndirectCommandsLayoutNV& args);


struct CmdSetDepthBias2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDepthBiasInfoEXT> pDepthBiasInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pDepthBiasInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDepthBias2EXT& args);


struct AcquireDrmDisplayEXT
{
    VkResult result;
    format::HandleId physicalDevice;
    int32_t drmFd;
    format::HandleId display;

    auto GetTuple() const { return std::tie(result, physicalDevice, drmFd, display); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, AcquireDrmDisplayEXT& args);


struct GetDrmDisplayEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    int32_t drmFd;
    uint32_t connectorId;
    HandlePointerDecoder<VkDisplayKHR> display;

    auto GetTuple() const { return std::tie(result, physicalDevice, drmFd, connectorId, display); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDrmDisplayEXT& args);


struct CreatePrivateDataSlotEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPrivateDataSlotCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkPrivateDataSlot> pPrivateDataSlot;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pPrivateDataSlot); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreatePrivateDataSlotEXT& args);


struct DestroyPrivateDataSlotEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId privateDataSlot;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, privateDataSlot, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyPrivateDataSlotEXT& args);


struct SetPrivateDataEXT
{
    VkResult result;
    format::HandleId device;
    VkObjectType objectType;
    uint64_t objectHandle;
    format::HandleId privateDataSlot;
    uint64_t data;

    auto GetTuple() const { return std::tie(result, device, objectType, objectHandle, privateDataSlot, data); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, SetPrivateDataEXT& args);


struct GetPrivateDataEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    VkObjectType objectType;
    uint64_t objectHandle;
    format::HandleId privateDataSlot;
    PointerDecoder<uint64_t> pData;

    auto GetTuple() const { return std::tie(device, objectType, objectHandle, privateDataSlot, pData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPrivateDataEXT& args);


struct QueueSetPerfHintQCOM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId queue;
    StructPointerDecoder<Decoded_VkPerfHintInfoQCOM> pPerfHintInfo;

    auto GetTuple() const { return std::tie(result, queue, pPerfHintInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, QueueSetPerfHintQCOM& args);


struct CmdDispatchTileQCOM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDispatchTileInfoQCOM> pDispatchTileInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pDispatchTileInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDispatchTileQCOM& args);


struct CmdBeginPerTileExecutionQCOM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkPerTileBeginInfoQCOM> pPerTileBeginInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pPerTileBeginInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBeginPerTileExecutionQCOM& args);


struct CmdEndPerTileExecutionQCOM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkPerTileEndInfoQCOM> pPerTileEndInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pPerTileEndInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdEndPerTileExecutionQCOM& args);


struct GetDescriptorSetLayoutSizeEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId layout;
    PointerDecoder<VkDeviceSize> pLayoutSizeInBytes;

    auto GetTuple() const { return std::tie(device, layout, pLayoutSizeInBytes); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDescriptorSetLayoutSizeEXT& args);


struct GetDescriptorSetLayoutBindingOffsetEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId layout;
    uint32_t binding;
    PointerDecoder<VkDeviceSize> pOffset;

    auto GetTuple() const { return std::tie(device, layout, binding, pOffset); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDescriptorSetLayoutBindingOffsetEXT& args);


struct GetDescriptorEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDescriptorGetInfoEXT> pDescriptorInfo;
    size_t dataSize;
    PointerDecoder<uint8_t> pDescriptor;

    auto GetTuple() const { return std::tie(device, pDescriptorInfo, dataSize, pDescriptor); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDescriptorEXT& args);


struct CmdBindDescriptorBuffersEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t bufferCount;
    StructPointerDecoder<Decoded_VkDescriptorBufferBindingInfoEXT> pBindingInfos;

    auto GetTuple() const { return std::tie(commandBuffer, bufferCount, pBindingInfos); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindDescriptorBuffersEXT& args);


struct CmdSetDescriptorBufferOffsetsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkPipelineBindPoint pipelineBindPoint;
    format::HandleId layout;
    uint32_t firstSet;
    uint32_t setCount;
    PointerDecoder<uint32_t> pBufferIndices;
    PointerDecoder<VkDeviceSize> pOffsets;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineBindPoint, layout, firstSet, setCount, pBufferIndices, pOffsets); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDescriptorBufferOffsetsEXT& args);


struct CmdBindDescriptorBufferEmbeddedSamplersEXT
{
    format::HandleId commandBuffer;
    VkPipelineBindPoint pipelineBindPoint;
    format::HandleId layout;
    uint32_t set;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineBindPoint, layout, set); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindDescriptorBufferEmbeddedSamplersEXT& args);


struct CmdSetFragmentShadingRateEnumNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkFragmentShadingRateNV shadingRate;
    PointerDecoder<VkFragmentShadingRateCombinerOpKHR> combinerOps;

    auto GetTuple() const { return std::tie(commandBuffer, shadingRate, combinerOps); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetFragmentShadingRateEnumNV& args);


struct GetDeviceFaultInfoEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceFaultCountsEXT> pFaultCounts;
    StructPointerDecoder<Decoded_VkDeviceFaultInfoEXT> pFaultInfo;

    auto GetTuple() const { return std::tie(result, device, pFaultCounts, pFaultInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceFaultInfoEXT& args);


struct AcquireWinrtDisplayNV
{
    VkResult result;
    format::HandleId physicalDevice;
    format::HandleId display;

    auto GetTuple() const { return std::tie(result, physicalDevice, display); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, AcquireWinrtDisplayNV& args);


struct GetWinrtDisplayNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    uint32_t deviceRelativeId;
    HandlePointerDecoder<VkDisplayKHR> pDisplay;

    auto GetTuple() const { return std::tie(result, physicalDevice, deviceRelativeId, pDisplay); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetWinrtDisplayNV& args);


struct CreateDirectFBSurfaceEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkDirectFBSurfaceCreateInfoEXT> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateDirectFBSurfaceEXT& args);


struct GetPhysicalDeviceDirectFBPresentationSupportEXT
{
    VkBool32 result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    uint64_t dfb;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, dfb); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceDirectFBPresentationSupportEXT& args);


struct CmdSetVertexInputEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t vertexBindingDescriptionCount;
    StructPointerDecoder<Decoded_VkVertexInputBindingDescription2EXT> pVertexBindingDescriptions;
    uint32_t vertexAttributeDescriptionCount;
    StructPointerDecoder<Decoded_VkVertexInputAttributeDescription2EXT> pVertexAttributeDescriptions;

    auto GetTuple() const { return std::tie(commandBuffer, vertexBindingDescriptionCount, pVertexBindingDescriptions, vertexAttributeDescriptionCount, pVertexAttributeDescriptions); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetVertexInputEXT& args);


struct GetMemoryZirconHandleFUCHSIA
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryGetZirconHandleInfoFUCHSIA> pGetZirconHandleInfo;
    PointerDecoder<uint32_t> pZirconHandle;

    auto GetTuple() const { return std::tie(result, device, pGetZirconHandleInfo, pZirconHandle); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetMemoryZirconHandleFUCHSIA& args);


struct GetMemoryZirconHandlePropertiesFUCHSIA
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    VkExternalMemoryHandleTypeFlagBits handleType;
    uint32_t zirconHandle;
    StructPointerDecoder<Decoded_VkMemoryZirconHandlePropertiesFUCHSIA> pMemoryZirconHandleProperties;

    auto GetTuple() const { return std::tie(result, device, handleType, zirconHandle, pMemoryZirconHandleProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetMemoryZirconHandlePropertiesFUCHSIA& args);


struct ImportSemaphoreZirconHandleFUCHSIA
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkImportSemaphoreZirconHandleInfoFUCHSIA> pImportSemaphoreZirconHandleInfo;

    auto GetTuple() const { return std::tie(result, device, pImportSemaphoreZirconHandleInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ImportSemaphoreZirconHandleFUCHSIA& args);


struct GetSemaphoreZirconHandleFUCHSIA
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkSemaphoreGetZirconHandleInfoFUCHSIA> pGetZirconHandleInfo;
    PointerDecoder<uint32_t> pZirconHandle;

    auto GetTuple() const { return std::tie(result, device, pGetZirconHandleInfo, pZirconHandle); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetSemaphoreZirconHandleFUCHSIA& args);


struct CmdBindInvocationMaskHUAWEI
{
    format::HandleId commandBuffer;
    format::HandleId imageView;
    VkImageLayout imageLayout;

    auto GetTuple() const { return std::tie(commandBuffer, imageView, imageLayout); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindInvocationMaskHUAWEI& args);


struct GetMemoryRemoteAddressNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryGetRemoteAddressInfoNV> pMemoryGetRemoteAddressInfo;
    PointerDecoder<uint64_t, void*> pAddress;

    auto GetTuple() const { return std::tie(result, device, pMemoryGetRemoteAddressInfo, pAddress); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetMemoryRemoteAddressNV& args);


struct CmdSetPatchControlPointsEXT
{
    format::HandleId commandBuffer;
    uint32_t patchControlPoints;

    auto GetTuple() const { return std::tie(commandBuffer, patchControlPoints); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetPatchControlPointsEXT& args);


struct CmdSetRasterizerDiscardEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 rasterizerDiscardEnable;

    auto GetTuple() const { return std::tie(commandBuffer, rasterizerDiscardEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetRasterizerDiscardEnableEXT& args);


struct CmdSetDepthBiasEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 depthBiasEnable;

    auto GetTuple() const { return std::tie(commandBuffer, depthBiasEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDepthBiasEnableEXT& args);


struct CmdSetLogicOpEXT
{
    format::HandleId commandBuffer;
    VkLogicOp logicOp;

    auto GetTuple() const { return std::tie(commandBuffer, logicOp); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetLogicOpEXT& args);


struct CmdSetPrimitiveRestartEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 primitiveRestartEnable;

    auto GetTuple() const { return std::tie(commandBuffer, primitiveRestartEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetPrimitiveRestartEnableEXT& args);


struct CreateScreenSurfaceQNX
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId instance;
    StructPointerDecoder<Decoded_VkScreenSurfaceCreateInfoQNX> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkSurfaceKHR> pSurface;

    auto GetTuple() const { return std::tie(result, instance, pCreateInfo, pAllocator, pSurface); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateScreenSurfaceQNX& args);


struct GetPhysicalDeviceScreenPresentationSupportQNX
{
    VkBool32 result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    uint64_t window;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, window); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceScreenPresentationSupportQNX& args);


struct CmdSetColorWriteEnableEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t attachmentCount;
    PointerDecoder<VkBool32> pColorWriteEnables;

    auto GetTuple() const { return std::tie(commandBuffer, attachmentCount, pColorWriteEnables); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetColorWriteEnableEXT& args);


struct CmdDrawMultiEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t drawCount;
    StructPointerDecoder<Decoded_VkMultiDrawInfoEXT> pVertexInfo;
    uint32_t instanceCount;
    uint32_t firstInstance;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, drawCount, pVertexInfo, instanceCount, firstInstance, stride); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawMultiEXT& args);


struct CmdDrawMultiIndexedEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t drawCount;
    StructPointerDecoder<Decoded_VkMultiDrawIndexedInfoEXT> pIndexInfo;
    uint32_t instanceCount;
    uint32_t firstInstance;
    uint32_t stride;
    PointerDecoder<int32_t> pVertexOffset;

    auto GetTuple() const { return std::tie(commandBuffer, drawCount, pIndexInfo, instanceCount, firstInstance, stride, pVertexOffset); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawMultiIndexedEXT& args);


struct CreateMicromapEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMicromapCreateInfoEXT> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkMicromapEXT> pMicromap;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pMicromap); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateMicromapEXT& args);


struct DestroyMicromapEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId micromap;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, micromap, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyMicromapEXT& args);


struct CmdBuildMicromapsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t infoCount;
    StructPointerDecoder<Decoded_VkMicromapBuildInfoEXT> pInfos;

    auto GetTuple() const { return std::tie(commandBuffer, infoCount, pInfos); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBuildMicromapsEXT& args);


struct BuildMicromapsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId deferredOperation;
    uint32_t infoCount;
    StructPointerDecoder<Decoded_VkMicromapBuildInfoEXT> pInfos;

    auto GetTuple() const { return std::tie(result, device, deferredOperation, infoCount, pInfos); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, BuildMicromapsEXT& args);


struct CopyMicromapEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId deferredOperation;
    StructPointerDecoder<Decoded_VkCopyMicromapInfoEXT> pInfo;

    auto GetTuple() const { return std::tie(result, device, deferredOperation, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CopyMicromapEXT& args);


struct CopyMicromapToMemoryEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId deferredOperation;
    StructPointerDecoder<Decoded_VkCopyMicromapToMemoryInfoEXT> pInfo;

    auto GetTuple() const { return std::tie(result, device, deferredOperation, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CopyMicromapToMemoryEXT& args);


struct CopyMemoryToMicromapEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId deferredOperation;
    StructPointerDecoder<Decoded_VkCopyMemoryToMicromapInfoEXT> pInfo;

    auto GetTuple() const { return std::tie(result, device, deferredOperation, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CopyMemoryToMicromapEXT& args);


struct WriteMicromapsPropertiesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t micromapCount;
    HandlePointerDecoder<VkMicromapEXT> pMicromaps;
    VkQueryType queryType;
    size_t dataSize;
    PointerDecoder<uint8_t> pData;
    size_t stride;

    auto GetTuple() const { return std::tie(result, device, micromapCount, pMicromaps, queryType, dataSize, pData, stride); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, WriteMicromapsPropertiesEXT& args);


struct CmdCopyMicromapEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyMicromapInfoEXT> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyMicromapEXT& args);


struct CmdCopyMicromapToMemoryEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyMicromapToMemoryInfoEXT> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyMicromapToMemoryEXT& args);


struct CmdCopyMemoryToMicromapEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyMemoryToMicromapInfoEXT> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyMemoryToMicromapEXT& args);


struct CmdWriteMicromapsPropertiesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t micromapCount;
    HandlePointerDecoder<VkMicromapEXT> pMicromaps;
    VkQueryType queryType;
    format::HandleId queryPool;
    uint32_t firstQuery;

    auto GetTuple() const { return std::tie(commandBuffer, micromapCount, pMicromaps, queryType, queryPool, firstQuery); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdWriteMicromapsPropertiesEXT& args);


struct GetDeviceMicromapCompatibilityEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMicromapVersionInfoEXT> pVersionInfo;
    PointerDecoder<VkAccelerationStructureCompatibilityKHR> pCompatibility;

    auto GetTuple() const { return std::tie(device, pVersionInfo, pCompatibility); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceMicromapCompatibilityEXT& args);


struct GetMicromapBuildSizesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    VkAccelerationStructureBuildTypeKHR buildType;
    StructPointerDecoder<Decoded_VkMicromapBuildInfoEXT> pBuildInfo;
    StructPointerDecoder<Decoded_VkMicromapBuildSizesInfoEXT> pSizeInfo;

    auto GetTuple() const { return std::tie(device, buildType, pBuildInfo, pSizeInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetMicromapBuildSizesEXT& args);


struct CmdDrawClusterHUAWEI
{
    format::HandleId commandBuffer;
    uint32_t groupCountX;
    uint32_t groupCountY;
    uint32_t groupCountZ;

    auto GetTuple() const { return std::tie(commandBuffer, groupCountX, groupCountY, groupCountZ); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawClusterHUAWEI& args);


struct CmdDrawClusterIndirectHUAWEI
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawClusterIndirectHUAWEI& args);


struct SetDeviceMemoryPriorityEXT
{
    format::HandleId device;
    format::HandleId memory;
    float priority;

    auto GetTuple() const { return std::tie(device, memory, priority); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, SetDeviceMemoryPriorityEXT& args);


struct CmdSetDispatchParametersARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDispatchParametersARM> pDispatchParameters;

    auto GetTuple() const { return std::tie(commandBuffer, pDispatchParameters); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDispatchParametersARM& args);


struct GetDescriptorSetLayoutHostMappingInfoVALVE
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDescriptorSetBindingReferenceVALVE> pBindingReference;
    StructPointerDecoder<Decoded_VkDescriptorSetLayoutHostMappingInfoVALVE> pHostMapping;

    auto GetTuple() const { return std::tie(device, pBindingReference, pHostMapping); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDescriptorSetLayoutHostMappingInfoVALVE& args);


struct GetDescriptorSetHostMappingVALVE
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId descriptorSet;
    PointerDecoder<uint64_t, void*> ppData;

    auto GetTuple() const { return std::tie(device, descriptorSet, ppData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDescriptorSetHostMappingVALVE& args);


struct GetPipelineIndirectMemoryRequirementsNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkComputePipelineCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pCreateInfo, pMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPipelineIndirectMemoryRequirementsNV& args);


struct CmdUpdatePipelineIndirectBufferNV
{
    format::HandleId commandBuffer;
    VkPipelineBindPoint pipelineBindPoint;
    format::HandleId pipeline;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineBindPoint, pipeline); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdUpdatePipelineIndirectBufferNV& args);


struct GetPipelineIndirectDeviceAddressNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkDeviceAddress result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPipelineIndirectDeviceAddressInfoNV> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPipelineIndirectDeviceAddressNV& args);


struct CmdSetDepthClampEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 depthClampEnable;

    auto GetTuple() const { return std::tie(commandBuffer, depthClampEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDepthClampEnableEXT& args);


struct CmdSetPolygonModeEXT
{
    format::HandleId commandBuffer;
    VkPolygonMode polygonMode;

    auto GetTuple() const { return std::tie(commandBuffer, polygonMode); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetPolygonModeEXT& args);


struct CmdSetRasterizationSamplesEXT
{
    format::HandleId commandBuffer;
    VkSampleCountFlagBits rasterizationSamples;

    auto GetTuple() const { return std::tie(commandBuffer, rasterizationSamples); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetRasterizationSamplesEXT& args);


struct CmdSetSampleMaskEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkSampleCountFlagBits samples;
    PointerDecoder<VkSampleMask> pSampleMask;

    auto GetTuple() const { return std::tie(commandBuffer, samples, pSampleMask); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetSampleMaskEXT& args);


struct CmdSetAlphaToCoverageEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 alphaToCoverageEnable;

    auto GetTuple() const { return std::tie(commandBuffer, alphaToCoverageEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetAlphaToCoverageEnableEXT& args);


struct CmdSetAlphaToOneEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 alphaToOneEnable;

    auto GetTuple() const { return std::tie(commandBuffer, alphaToOneEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetAlphaToOneEnableEXT& args);


struct CmdSetLogicOpEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 logicOpEnable;

    auto GetTuple() const { return std::tie(commandBuffer, logicOpEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetLogicOpEnableEXT& args);


struct CmdSetColorBlendEnableEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstAttachment;
    uint32_t attachmentCount;
    PointerDecoder<VkBool32> pColorBlendEnables;

    auto GetTuple() const { return std::tie(commandBuffer, firstAttachment, attachmentCount, pColorBlendEnables); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetColorBlendEnableEXT& args);


struct CmdSetColorBlendEquationEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstAttachment;
    uint32_t attachmentCount;
    StructPointerDecoder<Decoded_VkColorBlendEquationEXT> pColorBlendEquations;

    auto GetTuple() const { return std::tie(commandBuffer, firstAttachment, attachmentCount, pColorBlendEquations); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetColorBlendEquationEXT& args);


struct CmdSetColorWriteMaskEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstAttachment;
    uint32_t attachmentCount;
    PointerDecoder<VkColorComponentFlags> pColorWriteMasks;

    auto GetTuple() const { return std::tie(commandBuffer, firstAttachment, attachmentCount, pColorWriteMasks); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetColorWriteMaskEXT& args);


struct CmdSetTessellationDomainOriginEXT
{
    format::HandleId commandBuffer;
    VkTessellationDomainOrigin domainOrigin;

    auto GetTuple() const { return std::tie(commandBuffer, domainOrigin); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetTessellationDomainOriginEXT& args);


struct CmdSetRasterizationStreamEXT
{
    format::HandleId commandBuffer;
    uint32_t rasterizationStream;

    auto GetTuple() const { return std::tie(commandBuffer, rasterizationStream); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetRasterizationStreamEXT& args);


struct CmdSetConservativeRasterizationModeEXT
{
    format::HandleId commandBuffer;
    VkConservativeRasterizationModeEXT conservativeRasterizationMode;

    auto GetTuple() const { return std::tie(commandBuffer, conservativeRasterizationMode); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetConservativeRasterizationModeEXT& args);


struct CmdSetExtraPrimitiveOverestimationSizeEXT
{
    format::HandleId commandBuffer;
    float extraPrimitiveOverestimationSize;

    auto GetTuple() const { return std::tie(commandBuffer, extraPrimitiveOverestimationSize); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetExtraPrimitiveOverestimationSizeEXT& args);


struct CmdSetDepthClipEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 depthClipEnable;

    auto GetTuple() const { return std::tie(commandBuffer, depthClipEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDepthClipEnableEXT& args);


struct CmdSetSampleLocationsEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 sampleLocationsEnable;

    auto GetTuple() const { return std::tie(commandBuffer, sampleLocationsEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetSampleLocationsEnableEXT& args);


struct CmdSetColorBlendAdvancedEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstAttachment;
    uint32_t attachmentCount;
    StructPointerDecoder<Decoded_VkColorBlendAdvancedEXT> pColorBlendAdvanced;

    auto GetTuple() const { return std::tie(commandBuffer, firstAttachment, attachmentCount, pColorBlendAdvanced); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetColorBlendAdvancedEXT& args);


struct CmdSetProvokingVertexModeEXT
{
    format::HandleId commandBuffer;
    VkProvokingVertexModeEXT provokingVertexMode;

    auto GetTuple() const { return std::tie(commandBuffer, provokingVertexMode); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetProvokingVertexModeEXT& args);


struct CmdSetLineRasterizationModeEXT
{
    format::HandleId commandBuffer;
    VkLineRasterizationModeEXT lineRasterizationMode;

    auto GetTuple() const { return std::tie(commandBuffer, lineRasterizationMode); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetLineRasterizationModeEXT& args);


struct CmdSetLineStippleEnableEXT
{
    format::HandleId commandBuffer;
    VkBool32 stippledLineEnable;

    auto GetTuple() const { return std::tie(commandBuffer, stippledLineEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetLineStippleEnableEXT& args);


struct CmdSetDepthClipNegativeOneToOneEXT
{
    format::HandleId commandBuffer;
    VkBool32 negativeOneToOne;

    auto GetTuple() const { return std::tie(commandBuffer, negativeOneToOne); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDepthClipNegativeOneToOneEXT& args);


struct CmdSetViewportWScalingEnableNV
{
    format::HandleId commandBuffer;
    VkBool32 viewportWScalingEnable;

    auto GetTuple() const { return std::tie(commandBuffer, viewportWScalingEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetViewportWScalingEnableNV& args);


struct CmdSetViewportSwizzleNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t firstViewport;
    uint32_t viewportCount;
    StructPointerDecoder<Decoded_VkViewportSwizzleNV> pViewportSwizzles;

    auto GetTuple() const { return std::tie(commandBuffer, firstViewport, viewportCount, pViewportSwizzles); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetViewportSwizzleNV& args);


struct CmdSetCoverageToColorEnableNV
{
    format::HandleId commandBuffer;
    VkBool32 coverageToColorEnable;

    auto GetTuple() const { return std::tie(commandBuffer, coverageToColorEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetCoverageToColorEnableNV& args);


struct CmdSetCoverageToColorLocationNV
{
    format::HandleId commandBuffer;
    uint32_t coverageToColorLocation;

    auto GetTuple() const { return std::tie(commandBuffer, coverageToColorLocation); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetCoverageToColorLocationNV& args);


struct CmdSetCoverageModulationModeNV
{
    format::HandleId commandBuffer;
    VkCoverageModulationModeNV coverageModulationMode;

    auto GetTuple() const { return std::tie(commandBuffer, coverageModulationMode); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetCoverageModulationModeNV& args);


struct CmdSetCoverageModulationTableEnableNV
{
    format::HandleId commandBuffer;
    VkBool32 coverageModulationTableEnable;

    auto GetTuple() const { return std::tie(commandBuffer, coverageModulationTableEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetCoverageModulationTableEnableNV& args);


struct CmdSetCoverageModulationTableNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t coverageModulationTableCount;
    PointerDecoder<float> pCoverageModulationTable;

    auto GetTuple() const { return std::tie(commandBuffer, coverageModulationTableCount, pCoverageModulationTable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetCoverageModulationTableNV& args);


struct CmdSetShadingRateImageEnableNV
{
    format::HandleId commandBuffer;
    VkBool32 shadingRateImageEnable;

    auto GetTuple() const { return std::tie(commandBuffer, shadingRateImageEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetShadingRateImageEnableNV& args);


struct CmdSetRepresentativeFragmentTestEnableNV
{
    format::HandleId commandBuffer;
    VkBool32 representativeFragmentTestEnable;

    auto GetTuple() const { return std::tie(commandBuffer, representativeFragmentTestEnable); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetRepresentativeFragmentTestEnableNV& args);


struct CmdSetCoverageReductionModeNV
{
    format::HandleId commandBuffer;
    VkCoverageReductionModeNV coverageReductionMode;

    auto GetTuple() const { return std::tie(commandBuffer, coverageReductionMode); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetCoverageReductionModeNV& args);


struct CreateTensorARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkTensorCreateInfoARM> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkTensorARM> pTensor;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pTensor); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateTensorARM& args);


struct DestroyTensorARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId tensor;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, tensor, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyTensorARM& args);


struct CreateTensorViewARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkTensorViewCreateInfoARM> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkTensorViewARM> pView;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pView); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateTensorViewARM& args);


struct DestroyTensorViewARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId tensorView;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, tensorView, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyTensorViewARM& args);


struct GetTensorMemoryRequirementsARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkTensorMemoryRequirementsInfoARM> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetTensorMemoryRequirementsARM& args);


struct BindTensorMemoryARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t bindInfoCount;
    StructPointerDecoder<Decoded_VkBindTensorMemoryInfoARM> pBindInfos;

    auto GetTuple() const { return std::tie(result, device, bindInfoCount, pBindInfos); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, BindTensorMemoryARM& args);


struct GetDeviceTensorMemoryRequirementsARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDeviceTensorMemoryRequirementsARM> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceTensorMemoryRequirementsARM& args);


struct CmdCopyTensorARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyTensorInfoARM> pCopyTensorInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pCopyTensorInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyTensorARM& args);


struct GetPhysicalDeviceExternalTensorPropertiesARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceExternalTensorInfoARM> pExternalTensorInfo;
    StructPointerDecoder<Decoded_VkExternalTensorPropertiesARM> pExternalTensorProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pExternalTensorInfo, pExternalTensorProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceExternalTensorPropertiesARM& args);


struct GetShaderModuleIdentifierEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId shaderModule;
    StructPointerDecoder<Decoded_VkShaderModuleIdentifierEXT> pIdentifier;

    auto GetTuple() const { return std::tie(device, shaderModule, pIdentifier); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetShaderModuleIdentifierEXT& args);


struct GetShaderModuleCreateInfoIdentifierEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkShaderModuleCreateInfo> pCreateInfo;
    StructPointerDecoder<Decoded_VkShaderModuleIdentifierEXT> pIdentifier;

    auto GetTuple() const { return std::tie(device, pCreateInfo, pIdentifier); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetShaderModuleCreateInfoIdentifierEXT& args);


struct GetPhysicalDeviceOpticalFlowImageFormatsNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkOpticalFlowImageFormatInfoNV> pOpticalFlowImageFormatInfo;
    PointerDecoder<uint32_t> pFormatCount;
    StructPointerDecoder<Decoded_VkOpticalFlowImageFormatPropertiesNV> pImageFormatProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pOpticalFlowImageFormatInfo, pFormatCount, pImageFormatProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceOpticalFlowImageFormatsNV& args);


struct CreateOpticalFlowSessionNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkOpticalFlowSessionCreateInfoNV> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkOpticalFlowSessionNV> pSession;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pSession); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateOpticalFlowSessionNV& args);


struct DestroyOpticalFlowSessionNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId session;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, session, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyOpticalFlowSessionNV& args);


struct BindOpticalFlowSessionImageNV
{
    VkResult result;
    format::HandleId device;
    format::HandleId session;
    VkOpticalFlowSessionBindingPointNV bindingPoint;
    format::HandleId view;
    VkImageLayout layout;

    auto GetTuple() const { return std::tie(result, device, session, bindingPoint, view, layout); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, BindOpticalFlowSessionImageNV& args);


struct CmdOpticalFlowExecuteNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId session;
    StructPointerDecoder<Decoded_VkOpticalFlowExecuteInfoNV> pExecuteInfo;

    auto GetTuple() const { return std::tie(commandBuffer, session, pExecuteInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdOpticalFlowExecuteNV& args);


struct AntiLagUpdateAMD
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAntiLagDataAMD> pData;

    auto GetTuple() const { return std::tie(device, pData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, AntiLagUpdateAMD& args);


struct CreateShadersEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t createInfoCount;
    StructPointerDecoder<Decoded_VkShaderCreateInfoEXT> pCreateInfos;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkShaderEXT> pShaders;

    auto GetTuple() const { return std::tie(result, device, createInfoCount, pCreateInfos, pAllocator, pShaders); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateShadersEXT& args);


struct DestroyShaderEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId shader;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, shader, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyShaderEXT& args);


struct GetShaderBinaryDataEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId shader;
    PointerDecoder<size_t> pDataSize;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(result, device, shader, pDataSize, pData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetShaderBinaryDataEXT& args);


struct CmdBindShadersEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t stageCount;
    PointerDecoder<VkShaderStageFlagBits> pStages;
    HandlePointerDecoder<VkShaderEXT> pShaders;

    auto GetTuple() const { return std::tie(commandBuffer, stageCount, pStages, pShaders); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindShadersEXT& args);


struct CmdSetDepthClampRangeEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkDepthClampModeEXT depthClampMode;
    StructPointerDecoder<Decoded_VkDepthClampRangeEXT> pDepthClampRange;

    auto GetTuple() const { return std::tie(commandBuffer, depthClampMode, pDepthClampRange); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetDepthClampRangeEXT& args);


struct GetFramebufferTilePropertiesQCOM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId framebuffer;
    PointerDecoder<uint32_t> pPropertiesCount;
    StructPointerDecoder<Decoded_VkTilePropertiesQCOM> pProperties;

    auto GetTuple() const { return std::tie(result, device, framebuffer, pPropertiesCount, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetFramebufferTilePropertiesQCOM& args);


struct GetDynamicRenderingTilePropertiesQCOM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkRenderingInfo> pRenderingInfo;
    StructPointerDecoder<Decoded_VkTilePropertiesQCOM> pProperties;

    auto GetTuple() const { return std::tie(result, device, pRenderingInfo, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDynamicRenderingTilePropertiesQCOM& args);


struct GetPhysicalDeviceCooperativeVectorPropertiesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkCooperativeVectorPropertiesEXT> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pPropertyCount, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceCooperativeVectorPropertiesEXT& args);


struct GetPhysicalDeviceCooperativeVectorPropertiesNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkCooperativeVectorPropertiesEXT> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pPropertyCount, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceCooperativeVectorPropertiesNV& args);


struct ConvertCooperativeVectorMatrixEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkConvertCooperativeVectorMatrixInfoEXT> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ConvertCooperativeVectorMatrixEXT& args);


struct ConvertCooperativeVectorMatrixNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkConvertCooperativeVectorMatrixInfoEXT> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, ConvertCooperativeVectorMatrixNV& args);


struct CmdConvertCooperativeVectorMatrixEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t infoCount;
    StructPointerDecoder<Decoded_VkConvertCooperativeVectorMatrixInfoEXT> pInfos;

    auto GetTuple() const { return std::tie(commandBuffer, infoCount, pInfos); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdConvertCooperativeVectorMatrixEXT& args);


struct CmdConvertCooperativeVectorMatrixNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t infoCount;
    StructPointerDecoder<Decoded_VkConvertCooperativeVectorMatrixInfoEXT> pInfos;

    auto GetTuple() const { return std::tie(commandBuffer, infoCount, pInfos); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdConvertCooperativeVectorMatrixNV& args);


struct SetLatencySleepModeNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    StructPointerDecoder<Decoded_VkLatencySleepModeInfoNV> pSleepModeInfo;

    auto GetTuple() const { return std::tie(result, device, swapchain, pSleepModeInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, SetLatencySleepModeNV& args);


struct LatencySleepNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId swapchain;
    StructPointerDecoder<Decoded_VkLatencySleepInfoNV> pSleepInfo;

    auto GetTuple() const { return std::tie(result, device, swapchain, pSleepInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, LatencySleepNV& args);


struct SetLatencyMarkerNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId swapchain;
    StructPointerDecoder<Decoded_VkSetLatencyMarkerInfoNV> pLatencyMarkerInfo;

    auto GetTuple() const { return std::tie(device, swapchain, pLatencyMarkerInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, SetLatencyMarkerNV& args);


struct GetLatencyTimingsNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId swapchain;
    StructPointerDecoder<Decoded_VkGetLatencyMarkerInfoNV> pLatencyMarkerInfo;

    auto GetTuple() const { return std::tie(device, swapchain, pLatencyMarkerInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetLatencyTimingsNV& args);


struct QueueNotifyOutOfBandNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId queue;
    StructPointerDecoder<Decoded_VkOutOfBandQueueTypeInfoNV> pQueueTypeInfo;

    auto GetTuple() const { return std::tie(queue, pQueueTypeInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, QueueNotifyOutOfBandNV& args);


struct CreateDataGraphPipelinesARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId deferredOperation;
    format::HandleId pipelineCache;
    uint32_t createInfoCount;
    StructPointerDecoder<Decoded_VkDataGraphPipelineCreateInfoARM> pCreateInfos;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkPipeline> pPipelines;

    auto GetTuple() const { return std::tie(result, device, deferredOperation, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateDataGraphPipelinesARM& args);


struct CreateDataGraphPipelineSessionARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDataGraphPipelineSessionCreateInfoARM> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkDataGraphPipelineSessionARM> pSession;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pSession); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateDataGraphPipelineSessionARM& args);


struct GetDataGraphPipelineSessionBindPointRequirementsARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDataGraphPipelineSessionBindPointRequirementsInfoARM> pInfo;
    PointerDecoder<uint32_t> pBindPointRequirementCount;
    StructPointerDecoder<Decoded_VkDataGraphPipelineSessionBindPointRequirementARM> pBindPointRequirements;

    auto GetTuple() const { return std::tie(result, device, pInfo, pBindPointRequirementCount, pBindPointRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDataGraphPipelineSessionBindPointRequirementsARM& args);


struct GetDataGraphPipelineSessionMemoryRequirementsARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDataGraphPipelineSessionMemoryRequirementsInfoARM> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDataGraphPipelineSessionMemoryRequirementsARM& args);


struct BindDataGraphPipelineSessionMemoryARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t bindInfoCount;
    StructPointerDecoder<Decoded_VkBindDataGraphPipelineSessionMemoryInfoARM> pBindInfos;

    auto GetTuple() const { return std::tie(result, device, bindInfoCount, pBindInfos); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, BindDataGraphPipelineSessionMemoryARM& args);


struct DestroyDataGraphPipelineSessionARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId session;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, session, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyDataGraphPipelineSessionARM& args);


struct CmdDispatchDataGraphARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    format::HandleId session;
    StructPointerDecoder<Decoded_VkDataGraphPipelineDispatchInfoARM> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, session, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDispatchDataGraphARM& args);


struct GetDataGraphPipelineAvailablePropertiesARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDataGraphPipelineInfoARM> pPipelineInfo;
    PointerDecoder<uint32_t> pPropertiesCount;
    PointerDecoder<VkDataGraphPipelinePropertyARM> pProperties;

    auto GetTuple() const { return std::tie(result, device, pPipelineInfo, pPropertiesCount, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDataGraphPipelineAvailablePropertiesARM& args);


struct GetDataGraphPipelinePropertiesARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkDataGraphPipelineInfoARM> pPipelineInfo;
    uint32_t propertiesCount;
    StructPointerDecoder<Decoded_VkDataGraphPipelinePropertyQueryResultARM> pProperties;

    auto GetTuple() const { return std::tie(result, device, pPipelineInfo, propertiesCount, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDataGraphPipelinePropertiesARM& args);


struct GetPhysicalDeviceQueueFamilyDataGraphPropertiesARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    PointerDecoder<uint32_t> pQueueFamilyDataGraphPropertyCount;
    StructPointerDecoder<Decoded_VkQueueFamilyDataGraphPropertiesARM> pQueueFamilyDataGraphProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, pQueueFamilyDataGraphPropertyCount, pQueueFamilyDataGraphProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceQueueFamilyDataGraphPropertiesARM& args);


struct GetPhysicalDeviceQueueFamilyDataGraphProcessingEnginePropertiesARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceQueueFamilyDataGraphProcessingEngineInfoARM> pQueueFamilyDataGraphProcessingEngineInfo;
    StructPointerDecoder<Decoded_VkQueueFamilyDataGraphProcessingEnginePropertiesARM> pQueueFamilyDataGraphProcessingEngineProperties;

    auto GetTuple() const { return std::tie(physicalDevice, pQueueFamilyDataGraphProcessingEngineInfo, pQueueFamilyDataGraphProcessingEngineProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceQueueFamilyDataGraphProcessingEnginePropertiesARM& args);


struct CmdSetAttachmentFeedbackLoopEnableEXT
{
    format::HandleId commandBuffer;
    VkImageAspectFlags aspectMask;

    auto GetTuple() const { return std::tie(commandBuffer, aspectMask); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetAttachmentFeedbackLoopEnableEXT& args);


struct CmdBindTileMemoryQCOM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkTileMemoryBindInfoQCOM> pTileMemoryBindInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pTileMemoryBindInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBindTileMemoryQCOM& args);


struct CmdDecompressMemoryEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkDecompressMemoryInfoEXT> pDecompressMemoryInfoEXT;

    auto GetTuple() const { return std::tie(commandBuffer, pDecompressMemoryInfoEXT); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDecompressMemoryEXT& args);


struct CmdDecompressMemoryIndirectCountEXT
{
    format::HandleId commandBuffer;
    VkMemoryDecompressionMethodFlagsEXT decompressionMethod;
    VkDeviceAddress indirectCommandsAddress;
    VkDeviceAddress indirectCommandsCountAddress;
    uint32_t maxDecompressionCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, decompressionMethod, indirectCommandsAddress, indirectCommandsCountAddress, maxDecompressionCount, stride); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDecompressMemoryIndirectCountEXT& args);


struct GetPartitionedAccelerationStructuresBuildSizesNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkPartitionedAccelerationStructureInstancesInputNV> pInfo;
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildSizesInfoKHR> pSizeInfo;

    auto GetTuple() const { return std::tie(device, pInfo, pSizeInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPartitionedAccelerationStructuresBuildSizesNV& args);


struct CmdBuildPartitionedAccelerationStructuresNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkBuildPartitionedAccelerationStructureInfoNV> pBuildInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pBuildInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBuildPartitionedAccelerationStructuresNV& args);


struct GetGeneratedCommandsMemoryRequirementsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkGeneratedCommandsMemoryRequirementsInfoEXT> pInfo;
    StructPointerDecoder<Decoded_VkMemoryRequirements2> pMemoryRequirements;

    auto GetTuple() const { return std::tie(device, pInfo, pMemoryRequirements); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetGeneratedCommandsMemoryRequirementsEXT& args);


struct CmdPreprocessGeneratedCommandsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkGeneratedCommandsInfoEXT> pGeneratedCommandsInfo;
    format::HandleId stateCommandBuffer;

    auto GetTuple() const { return std::tie(commandBuffer, pGeneratedCommandsInfo, stateCommandBuffer); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdPreprocessGeneratedCommandsEXT& args);


struct CmdExecuteGeneratedCommandsEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    VkBool32 isPreprocessed;
    StructPointerDecoder<Decoded_VkGeneratedCommandsInfoEXT> pGeneratedCommandsInfo;

    auto GetTuple() const { return std::tie(commandBuffer, isPreprocessed, pGeneratedCommandsInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdExecuteGeneratedCommandsEXT& args);


struct CreateIndirectCommandsLayoutEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkIndirectCommandsLayoutCreateInfoEXT> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkIndirectCommandsLayoutEXT> pIndirectCommandsLayout;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pIndirectCommandsLayout); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateIndirectCommandsLayoutEXT& args);


struct DestroyIndirectCommandsLayoutEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId indirectCommandsLayout;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, indirectCommandsLayout, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyIndirectCommandsLayoutEXT& args);


struct CreateIndirectExecutionSetEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkIndirectExecutionSetCreateInfoEXT> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkIndirectExecutionSetEXT> pIndirectExecutionSet;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pIndirectExecutionSet); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateIndirectExecutionSetEXT& args);


struct DestroyIndirectExecutionSetEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId indirectExecutionSet;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, indirectExecutionSet, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyIndirectExecutionSetEXT& args);


struct UpdateIndirectExecutionSetPipelineEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId indirectExecutionSet;
    uint32_t executionSetWriteCount;
    StructPointerDecoder<Decoded_VkWriteIndirectExecutionSetPipelineEXT> pExecutionSetWrites;

    auto GetTuple() const { return std::tie(device, indirectExecutionSet, executionSetWriteCount, pExecutionSetWrites); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, UpdateIndirectExecutionSetPipelineEXT& args);


struct UpdateIndirectExecutionSetShaderEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId indirectExecutionSet;
    uint32_t executionSetWriteCount;
    StructPointerDecoder<Decoded_VkWriteIndirectExecutionSetShaderEXT> pExecutionSetWrites;

    auto GetTuple() const { return std::tie(device, indirectExecutionSet, executionSetWriteCount, pExecutionSetWrites); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, UpdateIndirectExecutionSetShaderEXT& args);


struct GetPhysicalDeviceCooperativeMatrixFlexibleDimensionsPropertiesNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkCooperativeMatrixFlexibleDimensionsPropertiesNV> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pPropertyCount, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceCooperativeMatrixFlexibleDimensionsPropertiesNV& args);


struct GetMemoryMetalHandleEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkMemoryGetMetalHandleInfoEXT> pGetMetalHandleInfo;
    PointerDecoder<uint64_t, void*> pHandle;

    auto GetTuple() const { return std::tie(result, device, pGetMetalHandleInfo, pHandle); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetMemoryMetalHandleEXT& args);


struct GetMemoryMetalHandlePropertiesEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    VkExternalMemoryHandleTypeFlagBits handleType;
    uint64_t pHandle;
    StructPointerDecoder<Decoded_VkMemoryMetalHandlePropertiesEXT> pMemoryMetalHandleProperties;

    auto GetTuple() const { return std::tie(result, device, handleType, pHandle, pMemoryMetalHandleProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetMemoryMetalHandlePropertiesEXT& args);


struct EnumeratePhysicalDeviceQueueFamilyPerformanceCountersByRegionARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    PointerDecoder<uint32_t> pCounterCount;
    StructPointerDecoder<Decoded_VkPerformanceCounterARM> pCounters;
    StructPointerDecoder<Decoded_VkPerformanceCounterDescriptionARM> pCounterDescriptions;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, pCounterCount, pCounters, pCounterDescriptions); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, EnumeratePhysicalDeviceQueueFamilyPerformanceCountersByRegionARM& args);


struct CmdEndRendering2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkRenderingEndInfoKHR> pRenderingEndInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pRenderingEndInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdEndRendering2EXT& args);


struct CmdBeginCustomResolveEXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkBeginCustomResolveInfoEXT> pBeginCustomResolveInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pBeginCustomResolveInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBeginCustomResolveEXT& args);


struct GetPhysicalDeviceQueueFamilyDataGraphOpticalFlowImageFormatsARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    StructPointerDecoder<Decoded_VkQueueFamilyDataGraphPropertiesARM> pQueueFamilyDataGraphProperties;
    StructPointerDecoder<Decoded_VkDataGraphOpticalFlowImageFormatInfoARM> pOpticalFlowImageFormatInfo;
    PointerDecoder<uint32_t> pFormatCount;
    StructPointerDecoder<Decoded_VkDataGraphOpticalFlowImageFormatPropertiesARM> pImageFormatProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, pQueueFamilyDataGraphProperties, pOpticalFlowImageFormatInfo, pFormatCount, pImageFormatProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceQueueFamilyDataGraphOpticalFlowImageFormatsARM& args);


struct GetPhysicalDeviceQueueFamilyDataGraphEngineOperationPropertiesARM
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    uint32_t queueFamilyIndex;
    StructPointerDecoder<Decoded_VkQueueFamilyDataGraphPropertiesARM> pQueueFamilyDataGraphProperties;
    StructPointerDecoder<Decoded_VkBaseOutStructure> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, queueFamilyIndex, pQueueFamilyDataGraphProperties, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceQueueFamilyDataGraphEngineOperationPropertiesARM& args);


struct CmdSetComputeOccupancyPriorityNV
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkComputeOccupancyPriorityParametersNV> pParameters;

    auto GetTuple() const { return std::tie(commandBuffer, pParameters); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetComputeOccupancyPriorityNV& args);


struct GetPhysicalDeviceCooperativeMatrixProperties2EXT
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId physicalDevice;
    StructPointerDecoder<Decoded_VkPhysicalDeviceCooperativeMatrixInfo2EXT> pCooperativeMatrixInfo;
    PointerDecoder<uint32_t> pPropertyCount;
    StructPointerDecoder<Decoded_VkCooperativeMatrixProperties2EXT> pProperties;

    auto GetTuple() const { return std::tie(result, physicalDevice, pCooperativeMatrixInfo, pPropertyCount, pProperties); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetPhysicalDeviceCooperativeMatrixProperties2EXT& args);


struct CmdSetPrimitiveRestartIndexEXT
{
    format::HandleId commandBuffer;
    uint32_t primitiveRestartIndex;

    auto GetTuple() const { return std::tie(commandBuffer, primitiveRestartIndex); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetPrimitiveRestartIndexEXT& args);


struct CreateAccelerationStructureKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAccelerationStructureCreateInfoKHR> pCreateInfo;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;
    HandlePointerDecoder<VkAccelerationStructureKHR> pAccelerationStructure;

    auto GetTuple() const { return std::tie(result, device, pCreateInfo, pAllocator, pAccelerationStructure); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CreateAccelerationStructureKHR& args);


struct DestroyAccelerationStructureKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    format::HandleId accelerationStructure;
    StructPointerDecoder<Decoded_VkAllocationCallbacks> pAllocator;

    auto GetTuple() const { return std::tie(device, accelerationStructure, pAllocator); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, DestroyAccelerationStructureKHR& args);


struct CmdBuildAccelerationStructuresKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t infoCount;
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildGeometryInfoKHR> pInfos;
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildRangeInfoKHR*> ppBuildRangeInfos;

    auto GetTuple() const { return std::tie(commandBuffer, infoCount, pInfos, ppBuildRangeInfos); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBuildAccelerationStructuresKHR& args);


struct CmdBuildAccelerationStructuresIndirectKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t infoCount;
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildGeometryInfoKHR> pInfos;
    PointerDecoder<VkDeviceAddress> pIndirectDeviceAddresses;
    PointerDecoder<uint32_t> pIndirectStrides;
    PointerDecoder<uint32_t*> ppMaxPrimitiveCounts;

    auto GetTuple() const { return std::tie(commandBuffer, infoCount, pInfos, pIndirectDeviceAddresses, pIndirectStrides, ppMaxPrimitiveCounts); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdBuildAccelerationStructuresIndirectKHR& args);


struct CopyAccelerationStructureToMemoryKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId deferredOperation;
    StructPointerDecoder<Decoded_VkCopyAccelerationStructureToMemoryInfoKHR> pInfo;

    auto GetTuple() const { return std::tie(result, device, deferredOperation, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CopyAccelerationStructureToMemoryKHR& args);


struct CopyMemoryToAccelerationStructureKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId deferredOperation;
    StructPointerDecoder<Decoded_VkCopyMemoryToAccelerationStructureInfoKHR> pInfo;

    auto GetTuple() const { return std::tie(result, device, deferredOperation, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CopyMemoryToAccelerationStructureKHR& args);


struct WriteAccelerationStructuresPropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    uint32_t accelerationStructureCount;
    HandlePointerDecoder<VkAccelerationStructureKHR> pAccelerationStructures;
    VkQueryType queryType;
    size_t dataSize;
    PointerDecoder<uint8_t> pData;
    size_t stride;

    auto GetTuple() const { return std::tie(result, device, accelerationStructureCount, pAccelerationStructures, queryType, dataSize, pData, stride); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, WriteAccelerationStructuresPropertiesKHR& args);


struct CmdCopyAccelerationStructureKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyAccelerationStructureInfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyAccelerationStructureKHR& args);


struct CmdCopyAccelerationStructureToMemoryKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyAccelerationStructureToMemoryInfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyAccelerationStructureToMemoryKHR& args);


struct CmdCopyMemoryToAccelerationStructureKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkCopyMemoryToAccelerationStructureInfoKHR> pInfo;

    auto GetTuple() const { return std::tie(commandBuffer, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdCopyMemoryToAccelerationStructureKHR& args);


struct GetAccelerationStructureDeviceAddressKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkDeviceAddress result;
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAccelerationStructureDeviceAddressInfoKHR> pInfo;

    auto GetTuple() const { return std::tie(result, device, pInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetAccelerationStructureDeviceAddressKHR& args);


struct CmdWriteAccelerationStructuresPropertiesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    uint32_t accelerationStructureCount;
    HandlePointerDecoder<VkAccelerationStructureKHR> pAccelerationStructures;
    VkQueryType queryType;
    format::HandleId queryPool;
    uint32_t firstQuery;

    auto GetTuple() const { return std::tie(commandBuffer, accelerationStructureCount, pAccelerationStructures, queryType, queryPool, firstQuery); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdWriteAccelerationStructuresPropertiesKHR& args);


struct GetDeviceAccelerationStructureCompatibilityKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    StructPointerDecoder<Decoded_VkAccelerationStructureVersionInfoKHR> pVersionInfo;
    PointerDecoder<VkAccelerationStructureCompatibilityKHR> pCompatibility;

    auto GetTuple() const { return std::tie(device, pVersionInfo, pCompatibility); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetDeviceAccelerationStructureCompatibilityKHR& args);


struct GetAccelerationStructureBuildSizesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId device;
    VkAccelerationStructureBuildTypeKHR buildType;
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildGeometryInfoKHR> pBuildInfo;
    PointerDecoder<uint32_t> pMaxPrimitiveCounts;
    StructPointerDecoder<Decoded_VkAccelerationStructureBuildSizesInfoKHR> pSizeInfo;

    auto GetTuple() const { return std::tie(device, buildType, pBuildInfo, pMaxPrimitiveCounts, pSizeInfo); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetAccelerationStructureBuildSizesKHR& args);


struct CmdTraceRaysKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR> pRaygenShaderBindingTable;
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR> pMissShaderBindingTable;
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR> pHitShaderBindingTable;
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR> pCallableShaderBindingTable;
    uint32_t width;
    uint32_t height;
    uint32_t depth;

    auto GetTuple() const { return std::tie(commandBuffer, pRaygenShaderBindingTable, pMissShaderBindingTable, pHitShaderBindingTable, pCallableShaderBindingTable, width, height, depth); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdTraceRaysKHR& args);


struct GetRayTracingCaptureReplayShaderGroupHandlesKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    VkResult result;
    format::HandleId device;
    format::HandleId pipeline;
    uint32_t firstGroup;
    uint32_t groupCount;
    size_t dataSize;
    PointerDecoder<uint8_t> pData;

    auto GetTuple() const { return std::tie(result, device, pipeline, firstGroup, groupCount, dataSize, pData); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetRayTracingCaptureReplayShaderGroupHandlesKHR& args);


struct CmdTraceRaysIndirectKHR
{
    util::MonotonicAllocator arena{ kArgsArenaBlockSize };
    format::HandleId commandBuffer;
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR> pRaygenShaderBindingTable;
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR> pMissShaderBindingTable;
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR> pHitShaderBindingTable;
    StructPointerDecoder<Decoded_VkStridedDeviceAddressRegionKHR> pCallableShaderBindingTable;
    VkDeviceAddress indirectDeviceAddress;

    auto GetTuple() const { return std::tie(commandBuffer, pRaygenShaderBindingTable, pMissShaderBindingTable, pHitShaderBindingTable, pCallableShaderBindingTable, indirectDeviceAddress); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdTraceRaysIndirectKHR& args);


struct GetRayTracingShaderGroupStackSizeKHR
{
    VkDeviceSize result;
    format::HandleId device;
    format::HandleId pipeline;
    uint32_t group;
    VkShaderGroupShaderKHR groupShader;

    auto GetTuple() const { return std::tie(result, device, pipeline, group, groupShader); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, GetRayTracingShaderGroupStackSizeKHR& args);


struct CmdSetRayTracingPipelineStackSizeKHR
{
    format::HandleId commandBuffer;
    uint32_t pipelineStackSize;

    auto GetTuple() const { return std::tie(commandBuffer, pipelineStackSize); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdSetRayTracingPipelineStackSizeKHR& args);


struct CmdDrawMeshTasksEXT
{
    format::HandleId commandBuffer;
    uint32_t groupCountX;
    uint32_t groupCountY;
    uint32_t groupCountZ;

    auto GetTuple() const { return std::tie(commandBuffer, groupCountX, groupCountY, groupCountZ); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawMeshTasksEXT& args);


struct CmdDrawMeshTasksIndirectEXT
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    uint32_t drawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, drawCount, stride); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawMeshTasksIndirectEXT& args);


struct CmdDrawMeshTasksIndirectCountEXT
{
    format::HandleId commandBuffer;
    format::HandleId buffer;
    VkDeviceSize offset;
    format::HandleId countBuffer;
    VkDeviceSize countBufferOffset;
    uint32_t maxDrawCount;
    uint32_t stride;

    auto GetTuple() const { return std::tie(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride); }
};

size_t DecodeArgs(std::span<const uint8_t> bytes, CmdDrawMeshTasksIndirectCountEXT& args);


GFXRECON_END_NAMESPACE(args)
GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_GENERATED_VULKAN_DECODER_ARGS_H
