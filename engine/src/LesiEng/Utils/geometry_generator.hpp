#pragma once
#include <DirectXMath.h>
#include <directx/d3d12.h>
#include <type_traits>
#include <array>
#include <vector>

namespace lesi_geo_gen {

template<typename T>
inline constexpr DXGI_FORMAT dxgi_index_format{DXGI_FORMAT_UNKNOWN};
template<>
inline constexpr DXGI_FORMAT dxgi_index_format<uint16_t>{DXGI_FORMAT_R16_UINT};
template<>
inline constexpr DXGI_FORMAT dxgi_index_format<uint32_t>{DXGI_FORMAT_R32_UINT};

struct VertexPos final {
    DirectX::XMFLOAT3 pos;
};

struct VertexColor final {
    DirectX::XMFLOAT3 pos;
    DirectX::XMFLOAT4 color;
};

template<typename T> [[nodiscard]]
inline const std::vector<D3D12_INPUT_ELEMENT_DESC> GetD3DVertexLayout() noexcept = delete;

template<> [[nodiscard]]
inline const std::vector<D3D12_INPUT_ELEMENT_DESC> GetD3DVertexLayout<VertexPos>() noexcept {
    return {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, offsetof(VertexPos, pos), D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
    };
}

template<> [[nodiscard]]
inline const std::vector<D3D12_INPUT_ELEMENT_DESC> GetD3DVertexLayout<VertexColor>() noexcept {
    return {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, offsetof(VertexColor, pos), D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
        {"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, offsetof(VertexColor, color), D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0}
    };
}

struct MeshData final {
public:
    using index_t = uint16_t;
    using Vertex = VertexPos;

    std::vector<Vertex> vertices{};
    std::vector<index_t> indices{};
};

MeshData CreateBox() noexcept;
} // namespace lesi_geo_gen
