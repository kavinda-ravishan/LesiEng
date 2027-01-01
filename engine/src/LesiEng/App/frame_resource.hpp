#pragma once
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
    FrameResource(ID3D12Device* device, const UINT pass_count, const UINT object_count);
    ~FrameResource();

    DISABLE_COPY_AND_MOVE(FrameResource);

    // We cannot update a cbuffer until the GPU is done processing the
    // commands that reference it. So each frame needs their own cbuffers.
    std::unique_ptr<lesi_d3d_utils::UploadBuffer<PassConstants>> pass_cbuff{};
    std::unique_ptr<lesi_d3d_utils::UploadBuffer<ObjectConstants>> object_cbuff{};
};
