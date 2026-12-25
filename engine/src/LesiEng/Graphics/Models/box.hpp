#pragma once
#include <wrl/client.h>
#include <memory>
#include <LesiEng/Core/macros.hpp>
#include <LesiEng/Math/math_helper.hpp>
#include <LesiEng/Utils/upload_buffer.hpp>
#include <LesiEng/Graphics/graphics_resource.hpp>

class Box final : public GraphicsResource {
private:
    struct ObjectConstants {
        DirectX::XMFLOAT4X4 world_view_proj{MathHelper::Identity4x4()};
    };

public:
    Box(class Graphics &graphics);
    ~Box() = default;

    void Update() noexcept;
    void Bind(Graphics &graphics) const noexcept;
    void Draw(Graphics &graphics) const noexcept;

    DISABLE_COPY_AND_MOVE(Box);

private:
    const UINT _num_elements{1u};
    UINT _num_indices{};

    Microsoft::WRL::ComPtr<ID3D12Resource> _vertex_buffer_gpu{};
    Microsoft::WRL::ComPtr<ID3D12Resource> _vertex_buffer_uploader{};
    D3D12_VERTEX_BUFFER_VIEW _vertex_buffer_view{};

    Microsoft::WRL::ComPtr<ID3D12Resource> _index_buffer_gpu{};
    Microsoft::WRL::ComPtr<ID3D12Resource> _index_buffer_uploader{};
    D3D12_INDEX_BUFFER_VIEW _index_buffer_view{};

    // ==================== CBuf ====================
    std::unique_ptr<UploadBuffer<ObjectConstants>> _object_cbuff{};

    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> _cbv_heap{};
    Microsoft::WRL::ComPtr<ID3D12RootSignature> _root_signature{};
};
