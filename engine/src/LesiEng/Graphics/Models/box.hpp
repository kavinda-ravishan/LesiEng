#pragma once
#include <LesiEng/Core/macros.hpp>
#include <LesiEng/Graphics/graphics_resource.hpp>

class Box final : public GraphicsResource {
public:
    Box(class Graphics &graphics);
    ~Box() = default;

    void Bind(Graphics &graphics) const noexcept;
    void Draw(Graphics &graphics) const noexcept;

    DISABLE_COPY_AND_MOVE(Box);

private:
    UINT _num_indices{};

    Microsoft::WRL::ComPtr<ID3D12Resource> _vertex_buffer_gpu{};
    Microsoft::WRL::ComPtr<ID3D12Resource> _vertex_buffer_uploader{};
    D3D12_VERTEX_BUFFER_VIEW _vertex_buffer_view{};

    Microsoft::WRL::ComPtr<ID3D12Resource> _index_buffer_gpu{};
    Microsoft::WRL::ComPtr<ID3D12Resource> _index_buffer_uploader{};
    D3D12_INDEX_BUFFER_VIEW _index_buffer_view{};
};
