#include <LesiEng/Graphics/graphics_except.hpp>
#include <LesiEng/Utils/frame_resource.hpp>

lesi_d3d_utils::FrameResource::FrameResource(ID3D12Device* device, UINT pass_count, UINT object_count) {
    ThrowIfFailedGfx(
        device->CreateCommandAllocator(
            D3D12_COMMAND_LIST_TYPE_DIRECT,
            IID_PPV_ARGS(_cmd_list_alloc.GetAddressOf())
        )
    );
    
    _pass_cb = std::make_unique<UploadBuffer<PassConstants>>(device, pass_count, true);
    _object_cb = std::make_unique<UploadBuffer<ObjectConstants>>(device, object_count, true);
}

lesi_d3d_utils::FrameResource::~FrameResource() {}
