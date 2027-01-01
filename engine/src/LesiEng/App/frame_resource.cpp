#include <LesiEng/Graphics/graphics_except.hpp>
#include <LesiEng/Utils/upload_buffer.hpp>
#include <LesiEng/App/frame_resource.hpp>

FrameResource::FrameResource(ID3D12Device* device, const UINT object_count) {
    pass_cbuff = std::make_unique<lesi_d3d_utils::UploadBuffer<PassConstants>>(device, 1, true);
    object_cbuff = std::make_unique<lesi_d3d_utils::UploadBuffer<ObjectConstants>>(device, object_count, true);
}

FrameResource::~FrameResource() {}
