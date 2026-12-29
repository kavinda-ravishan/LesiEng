#pragma once
#include <wrl/client.h>
#include <directx/d3d12.h>
#include <memory>
#include <LesiEng/Core/macros.hpp>
#include <LesiEng/Graphics/graphics_except.hpp>
#include <LesiEng/Math/d3d_math.hpp>
#include <LesiEng/Utils/upload_buffer.hpp>

namespace lesi_d3d_utils {

struct PassConstants {
    DirectX::XMFLOAT4X4 world{lesi_d3d_math::Identity4x4()};
};
struct ObjectConstants {
    DirectX::XMFLOAT4X4 view{lesi_d3d_math::Identity4x4()};
    DirectX::XMFLOAT4X4 proj{lesi_d3d_math::Identity4x4()};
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
    std::unique_ptr<UploadBuffer<PassConstants>> _pass_cb{};
    std::unique_ptr<UploadBuffer<ObjectConstants>> _object_cb{};
    // Fence value to mark commands up to this fence point. This lets us
    // check if these frame resources are still in use by the GPU.
    UINT64 _fence{0};
};

FrameResource::FrameResource(ID3D12Device* device, UINT pass_count, UINT object_count) {
    ThrowIfFailedGfx(
        device->CreateCommandAllocator(
            D3D12_COMMAND_LIST_TYPE_DIRECT,
            IID_PPV_ARGS(_cmd_list_alloc.GetAddressOf())
        )
    );
    
    _pass_cb = std::make_unique<UploadBuffer<PassConstants>>(device, pass_count, true);
    _object_cb = std::make_unique<UploadBuffer<ObjectConstants>>(device, object_count, true);
}

FrameResource::~FrameResource() {}

} // namespace lesi_d3d_utils
