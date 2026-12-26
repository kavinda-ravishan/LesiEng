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

int GraphicsResource::GetNumFramesInFlight(Graphics &graphics) noexcept {
    return graphics._num_frames_in_flight;
}

int GraphicsResource::GetSwapChainBufferCount(Graphics &graphics) noexcept
{
    return graphics._swap_chain_buffer_count;
}

DXGI_FORMAT GraphicsResource::GetBackBufferFormat(Graphics &graphics) noexcept {
    return graphics._back_buffer_format;
}

DXGI_FORMAT GraphicsResource::GetDepthStencilFormat(Graphics &graphics) noexcept {
    return graphics._depth_stencil_format;
}

bool GraphicsResource::Get4XMsaaState(Graphics &graphics) noexcept {
    return graphics._4x_msaa_state;
}

UINT GraphicsResource::Get4XMsaaQuality(Graphics &graphics) noexcept {
    return graphics._4x_msaa_quality;
}
