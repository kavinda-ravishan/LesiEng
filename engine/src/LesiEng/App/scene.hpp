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

class Scene final : public GraphicsResource {
private:
    // struct ObjectConstants {
    //     DirectX::XMFLOAT4X4 world_view_proj{lesi_d3d_math::Identity4x4()};
    // };

    struct PassConstants {
        DirectX::XMFLOAT4X4 view_proj{lesi_d3d_math::Identity4x4()};
    };
    struct ObjectConstants {
        DirectX::XMFLOAT4X4 world{lesi_d3d_math::Identity4x4()};
    };

public:
    Scene(class Graphics &graphics);
    ~Scene() = default;

    void BuildPSO(Graphics &graphics, bool wireframe = false);

    void Update(const float aspect_ratio, const float theta, const float phi, const float radius) noexcept;
    void Bind(Graphics &graphics) const noexcept;
    void Draw(Graphics &graphics) const noexcept;

    DISABLE_COPY_AND_MOVE(Scene);

private:
    // ==================== Scene Geometry ====================
    const char* _box_submesh_name{"box"};
    std::unique_ptr<lesi_d3d_utils::MeshGeometry> _scene_geo{};

    // ==================== CBuf ====================
    std::unique_ptr<lesi_d3d_utils::UploadBuffer<PassConstants>> _pass_cbuff{};
    std::unique_ptr<lesi_d3d_utils::UploadBuffer<ObjectConstants>> _object_cbuff{};

	UINT _cbv_srv_uav_descriptor_size{};
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> _cbv_heap{};
    Microsoft::WRL::ComPtr<ID3D12RootSignature> _root_signature{};

    // ==================== Shaders ====================
    Microsoft::WRL::ComPtr<ID3DBlob> _vs_byte_code{};
    Microsoft::WRL::ComPtr<ID3DBlob> _ps_byte_code{};

    std::vector<D3D12_INPUT_ELEMENT_DESC> _input_layout{};

    // ==================== PSO ====================
    Microsoft::WRL::ComPtr<ID3D12PipelineState> _pso{};
};
