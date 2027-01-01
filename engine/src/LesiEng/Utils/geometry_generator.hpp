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
    DirectX::XMFLOAT3 position;
};

struct VertexColor final {
    DirectX::XMFLOAT3 position;
    DirectX::XMFLOAT4 color;
};

struct VertexMain {
    VertexMain(){}
    VertexMain(
        const DirectX::XMFLOAT3& p, 
        const DirectX::XMFLOAT3& n, 
        const DirectX::XMFLOAT3& t, 
        const DirectX::XMFLOAT2& uv) :
        position(p), 
        normal(n), 
        tangent_u(t), 
        tex_c(uv){}
    VertexMain(
        float px, float py, float pz, 
        float nx, float ny, float nz,
        float tx, float ty, float tz,
        float u, float v) : 
        position(px,py,pz), 
        normal(nx,ny,nz),
        tangent_u(tx, ty, tz), 
        tex_c(u,v){}

    DirectX::XMFLOAT3 position{};
    DirectX::XMFLOAT3 normal{};
    DirectX::XMFLOAT3 tangent_u{};
    DirectX::XMFLOAT2 tex_c{};
};

template<typename T> [[nodiscard]]
inline const std::vector<D3D12_INPUT_ELEMENT_DESC> GetD3DVertexLayout() noexcept = delete;

template<> [[nodiscard]]
inline const std::vector<D3D12_INPUT_ELEMENT_DESC> GetD3DVertexLayout<VertexPos>() noexcept {
    return {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, offsetof(VertexPos, position), D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
    };
}

template<> [[nodiscard]]
inline const std::vector<D3D12_INPUT_ELEMENT_DESC> GetD3DVertexLayout<VertexColor>() noexcept {
    return {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, offsetof(VertexColor, position), D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
        {"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, offsetof(VertexColor, color), D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0}
    };
}

struct MeshData final {
public:
    using index_t = uint16_t;
    using Vertex = VertexMain;

    std::vector<Vertex> vertices{};
    std::vector<index_t> indices{};

    static Vertex MidPoint(const Vertex& v0, const Vertex& v1);
};

MeshData CreateBox(float width, float height, float depth, uint32_t num_subdivisions);
MeshData CreateGrid(float width, float depth, uint32_t m, uint32_t n);
MeshData CreateSphere(float radius, uint32_t slice_count, uint32_t stack_count);

void Subdivide(MeshData& mesh_data);
} // namespace lesi_geo_gen
