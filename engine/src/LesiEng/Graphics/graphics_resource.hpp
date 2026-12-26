#pragma once
#include <LesiEng/Graphics/graphics.hpp>

class GraphicsResource {
protected:
    static ID3D12Device* GetDevice(Graphics& graphics) noexcept;
    static ID3D12CommandQueue* GetCommandQueue(Graphics& graphics) noexcept;
    static ID3D12GraphicsCommandList* GetCommandList(Graphics& graphics) noexcept;

    static int GetNumFramesInFlight(Graphics& graphics) noexcept;
    static int GetSwapChainBufferCount(Graphics& graphics) noexcept;
    static DXGI_FORMAT GetBackBufferFormat(Graphics& graphics) noexcept;
    static DXGI_FORMAT GetDepthStencilFormat(Graphics& graphics) noexcept;

    static bool Get4XMsaaState(Graphics &graphics) noexcept;
    static UINT Get4XMsaaQuality(Graphics &graphics) noexcept;
};
