#include <LesiEng/Graphics/graphics_resource.hpp>

ID3D12Device *GraphicsResource::GetDevice(Graphics &graphics) noexcept {
    return graphics._device.Get();
}

ID3D12CommandQueue *GraphicsResource::GetCommandQueue(Graphics &graphics) noexcept {
    return graphics._command_queue.Get();
}

ID3D12GraphicsCommandList *GraphicsResource::GetCommandList(Graphics &graphics) noexcept {
    return graphics._command_list.Get();
}
