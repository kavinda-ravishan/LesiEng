#pragma once
#include <LesiEng/Graphics/graphics.hpp>

class GraphicsResource {
protected:
    static ID3D12Device* GetDevice(Graphics& graphics) noexcept;
    static ID3D12CommandQueue* GetCommandQueue(Graphics& graphics) noexcept;
    static ID3D12GraphicsCommandList* GetCommandList(Graphics& graphics) noexcept;
};
