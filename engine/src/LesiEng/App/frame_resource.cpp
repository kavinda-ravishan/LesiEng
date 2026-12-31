#include <LesiEng/Graphics/graphics_except.hpp>
#include <LesiEng/Utils/upload_buffer.hpp>
#include <LesiEng/App/frame_resource.hpp>

FrameResource::FrameResource(ID3D12Device* device, UINT pass_count, UINT object_count) {
    ThrowIfFailedGfx(
        device->CreateCommandAllocator(
            D3D12_COMMAND_LIST_TYPE_DIRECT,
            IID_PPV_ARGS(_cmd_list_alloc.GetAddressOf())
        )
    );
    
    _pass_cb = std::make_unique<lesi_d3d_utils::UploadBuffer<PassConstants>>(device, pass_count, true);
    _object_cb = std::make_unique<lesi_d3d_utils::UploadBuffer<ObjectConstants>>(device, object_count, true);
}

FrameResource::~FrameResource() {}
