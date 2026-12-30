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
    struct PassConstants;
    struct ObjectConstants;
}

// Lightweight structure stores parameters to draw a shape. This will
// vary from app-to-app.
struct RenderItem final {
public:
    const lesi_d3d_utils::SubmeshGeometry& GetSubmesh() const {
        return geo->draw_args[submesh_name];
    }

public:
	// World matrix of the shape that describes the object’s local space
	// relative to the world space, which defines the position, 
	// orientation, and scale of the object in the world.
	DirectX::XMFLOAT4X4 world{lesi_d3d_math::Identity4x4()};
	
	// Index into GPU constant buffer corresponding to the ObjectCB 
	// for this render item.
	UINT obj_cb_index{};
	
	// Geometry associated with this render-item. Note that multiple
	// render-items can share the same geometry.
	std::shared_ptr<lesi_d3d_utils::MeshGeometry> geo{};
    std::string submesh_name{};
};

class Scene final : public GraphicsResource {
public:
    Scene(class Graphics &graphics);
    ~Scene() = default;
    DISABLE_COPY_AND_MOVE(Scene);

    void BuildPSO(Graphics &graphics, bool wireframe = false);

    void OnResize(const float aspect_ratio) noexcept;

    void Update(const float theta, const float phi, const float radius) noexcept;
    void Bind(Graphics &graphics) const noexcept;
    void Draw(Graphics &graphics) const noexcept;

private:
	void UpdateCamera(const float theta, const float phi, const float radius) noexcept;
	void UpdateMainPassCB() noexcept;
	void UpdateObjectCBs() noexcept;

private:
    // ==================== Camera ====================
    DirectX::XMFLOAT4X4 _view{lesi_d3d_math::Identity4x4()};
    DirectX::XMFLOAT4X4 _proj{lesi_d3d_math::Identity4x4()};

    // ==================== Scene Geometry ====================
    const char* _box_submesh_name{"box"};
    const char* _box2_submesh_name{"box2"};
    std::shared_ptr<lesi_d3d_utils::MeshGeometry> _scene_geo{};
    std::vector<RenderItem> _render_items{};

    // ==================== CBuf ====================
    UINT _num_obj_cdvs{};
    UINT _num_pass_cdvs{};
    UINT _num_cdvs{};
    UINT _pass_cbv_offset{};

    std::unique_ptr<lesi_d3d_utils::UploadBuffer<lesi_d3d_utils::PassConstants>> _pass_cbuff{};
    std::unique_ptr<lesi_d3d_utils::UploadBuffer<lesi_d3d_utils::ObjectConstants>> _object_cbuff{};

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
