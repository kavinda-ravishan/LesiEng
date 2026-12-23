#include <DirectXMath.h>
#include <DirectXColors.h>
#include <wrl/client.h>
#include <directx/d3d12.h>
#include <LesiEng/Graphics/dxgi.hpp>
#include <directx/d3dx12.h>
#include <LesiEng/Graphics/graphics_except.hpp>
#include <LesiEng/Graphics/Models/box.hpp>

Microsoft::WRL::ComPtr<ID3D12Resource> CreateDefaultBuffer(
    ID3D12Device*                           device,
    ID3D12GraphicsCommandList*              cmd_list,
    const void*                             init_data,
    UINT64                                  byte_size,
    Microsoft::WRL::ComPtr<ID3D12Resource>& upload_buffer
)
{
    Microsoft::WRL::ComPtr<ID3D12Resource> default_buffer{};
    // Create the actual default buffer resource.
    auto heap_props_def = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_DEFAULT);
    auto resource_desc_def = CD3DX12_RESOURCE_DESC::Buffer(byte_size);
    ThrowIfFailedGfx(
        device->CreateCommittedResource(
            &heap_props_def,
            D3D12_HEAP_FLAG_NONE,
            &resource_desc_def,
            D3D12_RESOURCE_STATE_COMMON,
            nullptr,
            IID_PPV_ARGS(default_buffer.GetAddressOf())
        )
    );

    // In order to copy CPU memory data into our default buffer, we need
    // to create an intermediate upload heap.
    auto heap_props_upload = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_UPLOAD);
    auto resource_desc_upload = CD3DX12_RESOURCE_DESC::Buffer(byte_size);
    ThrowIfFailedGfx(
        device->CreateCommittedResource(
            &heap_props_upload,
            D3D12_HEAP_FLAG_NONE,
            &resource_desc_upload,
            D3D12_RESOURCE_STATE_GENERIC_READ,
            nullptr,
            IID_PPV_ARGS(upload_buffer.GetAddressOf())
        )
    );

    // Describe the data we want to copy into the default buffer.
    D3D12_SUBRESOURCE_DATA sub_resource_data {};
    sub_resource_data.pData = init_data;
    sub_resource_data.RowPitch = byte_size;
    sub_resource_data.SlicePitch = sub_resource_data.RowPitch;

    // Schedule to copy the data to the default buffer resource. 
    // At a high level, the helper function UpdateSubresources
    // will copy the CPU memory into the intermediate upload heap.
    // Then, using ID3D12CommandList::CopySubresourceRegion,
    // the intermediate upload heap data will be copied to mBuffer.
    auto resource_barrier_common2copy_dest = CD3DX12_RESOURCE_BARRIER::Transition(
        default_buffer.Get(), 
        D3D12_RESOURCE_STATE_COMMON, 
        D3D12_RESOURCE_STATE_COPY_DEST
    );
    cmd_list->ResourceBarrier(1, &resource_barrier_common2copy_dest);

    UpdateSubresources<1>(
        cmd_list, 
        default_buffer.Get(), 
        upload_buffer.Get(),
        0, 0, 1, &sub_resource_data
    );
    
    auto resource_barrier_copy_dest2generic_read = CD3DX12_RESOURCE_BARRIER::Transition(
        default_buffer.Get(),
        D3D12_RESOURCE_STATE_COPY_DEST, 
        D3D12_RESOURCE_STATE_GENERIC_READ
    );
    cmd_list->ResourceBarrier(1, &resource_barrier_copy_dest2generic_read);
    // Note: uploadBuffer has to be kept alive after the above function 
    // calls because the command list has not been executed yet that
    // performs the actual copy.
    // The caller can Release the uploadBuffer after it knows the copy
    // has been executed.

    return default_buffer;
}

Box::Box(Graphics &graphics) {

    // ==================== Vertex Buffer ====================

    struct Vertex {
        DirectX::XMFLOAT3 pos;
        DirectX::XMFLOAT4 color;
    };

    D3D12_INPUT_ELEMENT_DESC desc[] {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
        {"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0}
    };

    Vertex vertices[] {
        { DirectX::XMFLOAT3(-1.0f, -1.0f, -1.0f), DirectX::XMFLOAT4(DirectX::Colors::White) },
        { DirectX::XMFLOAT3(-1.0f, +1.0f, -1.0f), DirectX::XMFLOAT4(DirectX::Colors::Black) },
        { DirectX::XMFLOAT3(+1.0f, +1.0f, -1.0f), DirectX::XMFLOAT4(DirectX::Colors::Red) },
        { DirectX::XMFLOAT3(+1.0f, -1.0f, -1.0f), DirectX::XMFLOAT4(DirectX::Colors::Green) },
        { DirectX::XMFLOAT3(-1.0f, -1.0f, +1.0f), DirectX::XMFLOAT4(DirectX::Colors::Blue) },
        { DirectX::XMFLOAT3(-1.0f, +1.0f, +1.0f), DirectX::XMFLOAT4(DirectX::Colors::Yellow) },
        { DirectX::XMFLOAT3(+1.0f, +1.0f, +1.0f), DirectX::XMFLOAT4(DirectX::Colors::Cyan) },
        { DirectX::XMFLOAT3(+1.0f, -1.0f, +1.0f), DirectX::XMFLOAT4(DirectX::Colors::Magenta) }
    };

    const UINT64 vb_byte_size{std::size(vertices) * sizeof(Vertex)};
    _vertex_buffer_gpu = CreateDefaultBuffer(
        GetDevice(graphics),
        GetCommandList(graphics),
        vertices, 
        vb_byte_size, 
        _vertex_buffer_uploader
    );

    _vertex_buffer_view.BufferLocation = _vertex_buffer_gpu->GetGPUVirtualAddress();
    _vertex_buffer_view.StrideInBytes = sizeof(Vertex);
    _vertex_buffer_view.SizeInBytes = 8 * sizeof(Vertex);

    // ==================== Index Buffer ====================
    std::uint16_t indices[] {
        // front face
        0, 1, 2,
        0, 2, 3,
        // back face
        4, 6, 5,
        4, 7, 6,
        // left face
        4, 5, 1,
        4, 1, 0,
        // right face
        3, 2, 6,
        3, 6, 7,
        // top face
        1, 5, 6,
        1, 6, 2,
        // bottom face
        4, 0, 3,
        4, 3, 7
    };

    _num_indices = std::size(indices);

    const UINT ib_byte_size{_num_indices * static_cast<UINT>(sizeof(std::uint16_t))};
    _index_buffer_gpu = CreateDefaultBuffer(
        GetDevice(graphics),
        GetCommandList(graphics), 
        indices, 
        ib_byte_size, 
        _index_buffer_uploader
    );

    _index_buffer_view.BufferLocation = _index_buffer_gpu->GetGPUVirtualAddress();
    _index_buffer_view.Format = DXGI_FORMAT_R16_UINT;
    _index_buffer_view.SizeInBytes = ib_byte_size;
}

void Box::Bind(Graphics &graphics) const noexcept {
    D3D12_VERTEX_BUFFER_VIEW vertex_buffers[1]{ _vertex_buffer_view };
    GetCommandList(graphics)->IASetVertexBuffers(0, 1, vertex_buffers);

    D3D12_INDEX_BUFFER_VIEW index_buffers[1]{ _index_buffer_view };
    GetCommandList(graphics)->IASetIndexBuffer(index_buffers);
}

void Box::Draw(Graphics &graphics) const noexcept {
    GetCommandList(graphics)->DrawIndexedInstanced(_num_indices, 1, 0, 0, 0);
}
