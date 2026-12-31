#pragma once
#include <wrl/client.h>
#include <directx/d3d12.h>
#include <memory>
#include <LesiEng/Core/macros.hpp>
#include <LesiEng/Math/d3d_math.hpp>

namespace lesi_d3d_utils {
    template<typename T>
    class UploadBuffer;
}

struct PassConstants {
    DirectX::XMFLOAT4X4 view_proj{lesi_d3d_math::Identity4x4()};
};
struct ObjectConstants {
    DirectX::XMFLOAT4X4 world{lesi_d3d_math::Identity4x4()};
};

// Stores the resources needed for the CPU to build the command lists
// for a frame. The contents here will vary from app to app based on
// the needed resources.
struct FrameResource {
public:
    FrameResource(ID3D12Device* device, UINT pass_count, UINT object_count);
    ~FrameResource();

    DISABLE_COPY_AND_MOVE(FrameResource);

    // We cannot reset the allocator until the GPU is done processing the 
    // commands. So each frame needs their own allocator.
    Microsoft::WRL::ComPtr<ID3D12CommandAllocator> _cmd_list_alloc{};
    // We cannot update a cbuffer until the GPU is done processing the
    // commands that reference it. So each frame needs their own cbuffers.
    std::unique_ptr<lesi_d3d_utils::UploadBuffer<PassConstants>> _pass_cb{};
    std::unique_ptr<lesi_d3d_utils::UploadBuffer<ObjectConstants>> _object_cb{};
    // Fence value to mark commands up to this fence point. This lets us
    // check if these frame resources are still in use by the GPU.
    UINT64 _fence{0};
};
