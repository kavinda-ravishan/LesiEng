#pragma once
#include <DirectXMath.h>
#include <directx/d3d12.h>
#include <array>
#include <vector>

namespace lesi_geo_gen {

using index_t = uint16_t;
inline constexpr DXGI_FORMAT dxgi_index_format{DXGI_FORMAT_R16_UINT};

struct Vertex final {
    DirectX::XMFLOAT3 pos;
    DirectX::XMFLOAT4 color;
};

[[nodiscard]]
inline const std::vector<D3D12_INPUT_ELEMENT_DESC> GetD3DVertexLayout() noexcept {
    return {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
        {"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0}
    };
}

struct MeshData final {
public:
    std::vector<Vertex> vertices{};
    std::vector<index_t> indices{};
};

MeshData CreateBox() noexcept;

} // namespace lesi_geo_gen
