#pragma once
#include <wrl/client.h>
#include <memory>
#include <vector>
#include <LesiEng/Core/macros.hpp>
#include <LesiEng/Math/d3d_math.hpp>
#include <LesiEng/Utils/upload_buffer.hpp>
#include <LesiEng/Graphics/graphics_resource.hpp>

namespace lesi_d3d_utils {
    struct MeshGeometry;
}

class Box final : public GraphicsResource {
private:
    struct ObjectConstants {
        DirectX::XMFLOAT4X4 world_view_proj{lesi_d3d_math::Identity4x4()};
        float gtime{};
        float padding[3]{};
    };

public:
    Box(class Graphics &graphics);
    ~Box() = default;

    void Update(const float gtime, const float aspect_ratio, const float theta, const float phi, const float radius) noexcept;
    void Bind(Graphics &graphics) const noexcept;
    void Draw(Graphics &graphics) const noexcept;

    DISABLE_COPY_AND_MOVE(Box);

private:
    // ==================== Box Geometry ====================
    const char* _box_submesh_name{"box"};
    const char* _pyramid_submesh_name{"pyramid"};
    std::unique_ptr<lesi_d3d_utils::MeshGeometry> _box_geo{};
    UINT _num_meshes{};

    // ==================== CBuf ====================
    std::unique_ptr<lesi_d3d_utils::UploadBuffer<ObjectConstants>> _object_cbuff{};

    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> _cbv_heap{};
    Microsoft::WRL::ComPtr<ID3D12RootSignature> _root_signature{};
    UINT _cbv_descriptor_size{};

    // ==================== Shaders ====================
    Microsoft::WRL::ComPtr<ID3DBlob> _vs_byte_code{};
    Microsoft::WRL::ComPtr<ID3DBlob> _ps_byte_code{};

    std::vector<D3D12_INPUT_ELEMENT_DESC> _input_layout{};

    // ==================== PSO ====================
    Microsoft::WRL::ComPtr<ID3D12PipelineState> _pso{};
};
