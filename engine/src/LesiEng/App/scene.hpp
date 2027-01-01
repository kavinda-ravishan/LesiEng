#pragma once
#include <wrl/client.h>
#include <memory>
#include <vector>
#include <queue>
#include <LesiEng/Core/macros.hpp>
#include <LesiEng/Math/d3d_math.hpp>
#include <LesiEng/Graphics/graphics_resource.hpp>

namespace lesi_d3d_utils {
    template<typename T>
    class UploadBuffer;
    struct SubmeshGeometry;
    struct MeshGeometry;
}

class Scene final : public GraphicsResource {
public:
    Scene(class Graphics &graphics, const UINT num_frames_in_flight);
    ~Scene();
    DISABLE_COPY_AND_MOVE(Scene);

    void BuildPSO(Graphics &graphics, bool wireframe = false);

    void OnResize(const float aspect_ratio) noexcept;

    void Update(const float theta, const float phi, const float radius) noexcept;
    void Bind(Graphics &graphics) const noexcept;
    void Draw(Graphics &graphics) const noexcept;

private:
	void UpdateCamera(const float theta, const float phi, const float radius) noexcept;
	void UpdateObjectCBs() noexcept;
	void UpdateMainPassCB() noexcept;

private:
    // ==================== Camera ====================
    DirectX::XMFLOAT4X4 _view{lesi_d3d_math::Identity4x4()};
    DirectX::XMFLOAT4X4 _proj{lesi_d3d_math::Identity4x4()};

    // ==================== Scene Geometry ====================
    const char* _box_submesh_name{"box"};
    const char* _grid_submesh_name{"grid"};
    const char* _sphere_submesh_name{"sphere"};
    std::shared_ptr<lesi_d3d_utils::MeshGeometry> _scene_geo{};
    std::vector<std::unique_ptr<struct RenderItem>> _render_items{};

    // ==================== Frame Resources ====================
    std::vector<std::unique_ptr<struct FrameResource>> _frame_resources{};
    struct FrameResource* _curr_frame_resource{};
    UINT _curr_frame_resource_index{};

    // ==================== CBuf ====================
    UINT _num_obj_cdvs{};
    UINT _num_pass_cdvs{};
    UINT _num_cdvs{};
    UINT _pass_cbv_offset{};

	UINT _cbv_srv_uav_descriptor_size{};
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> _cbv_heap{};
    Microsoft::WRL::ComPtr<ID3D12RootSignature> _root_signature{};

    // ==================== Shaders ====================
    Microsoft::WRL::ComPtr<ID3DBlob> _vs_byte_code{};
    Microsoft::WRL::ComPtr<ID3DBlob> _ps_byte_code{};

    std::vector<D3D12_INPUT_ELEMENT_DESC> _input_layout{};

    // ==================== PSO ====================
    std::queue<Microsoft::WRL::ComPtr<ID3D12PipelineState>> _pso{};
    const D3D_PRIMITIVE_TOPOLOGY _primitive_topology{D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST};
    const D3D12_PRIMITIVE_TOPOLOGY_TYPE _primitive_topology_type{D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE};
};
