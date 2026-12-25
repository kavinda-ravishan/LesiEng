#include <DirectXMath.h>
#include <DirectXColors.h>
#include <directx/d3d12.h>
#include <LesiEng/Graphics/dxgi.hpp>
#include <directx/d3dx12.h>
#include <LesiEng/Graphics/graphics_except.hpp>
#include <LesiEng/Utils/d3d_utils.hpp>
#include <LesiEng/Graphics/Models/box.hpp>

Box::Box(Graphics &graphics) {
    // ==================== Vertex Buffer ====================
    {
        struct Vertex {
            DirectX::XMFLOAT3 pos;
            DirectX::XMFLOAT4 color;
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
        _vertex_buffer_gpu = D3DUtil::CreateDefaultBuffer(
            GetDevice(graphics),
            GetCommandList(graphics),
            vertices, 
            vb_byte_size, 
            _vertex_buffer_uploader
        );

        _vertex_buffer_view.BufferLocation = _vertex_buffer_gpu->GetGPUVirtualAddress();
        _vertex_buffer_view.StrideInBytes = sizeof(Vertex);
        _vertex_buffer_view.SizeInBytes = 8 * sizeof(Vertex);
    }
    
    // ==================== Index Buffer ====================
    {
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
        _index_buffer_gpu = D3DUtil::CreateDefaultBuffer(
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

    // ==================== Build Descriptor Heaps ====================
    {
        D3D12_DESCRIPTOR_HEAP_DESC cbv_heap_desc{};
        cbv_heap_desc.NumDescriptors = 1;
        cbv_heap_desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
        cbv_heap_desc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;
        cbv_heap_desc.NodeMask = 0;

        GetDevice(graphics)->CreateDescriptorHeap(
            &cbv_heap_desc,
            IID_PPV_ARGS(&_cbv_heap)
        );

        // ==================== Build Constant Buffers ====================
        // Constant buffer to store the constants of _num_elements object.
        _object_cbuff = std::make_unique<UploadBuffer<ObjectConstants>>(GetDevice(graphics), _num_elements, true);
        const UINT obj_cb_byte_size = _object_cbuff->GetElementByteSize();
        
        // Address to start of the buffer (0th constant buffer).
        D3D12_GPU_VIRTUAL_ADDRESS cb_address = _object_cbuff->Resource()->GetGPUVirtualAddress();
        
        // Offset to the ith object constant buffer in the buffer.
        constexpr int box_cbuf_index = 0;
        cb_address += (box_cbuf_index * obj_cb_byte_size);
        
        D3D12_CONSTANT_BUFFER_VIEW_DESC cbv_desc{};
        cbv_desc.BufferLocation = cb_address;
        cbv_desc.SizeInBytes = obj_cb_byte_size;
        
        GetDevice(graphics)->CreateConstantBufferView(
            &cbv_desc,
            _cbv_heap->GetCPUDescriptorHandleForHeapStart()
        );
    }
    
    // ==================== Build Root Signature ====================
    {
        // Root parameter can be a table, root descriptor or root constants.
        CD3DX12_ROOT_PARAMETER slot_root_parameter[1]{};
        // Create a single descriptor table of CBVs.
        CD3DX12_DESCRIPTOR_RANGE cbv_table{};
        cbv_table.Init(
            D3D12_DESCRIPTOR_RANGE_TYPE_CBV, 
            1, // Number of descriptors in table
            0  // base shader register arguments are bound to for this root (register(b0))
        );
        slot_root_parameter[0].InitAsDescriptorTable(
            1,         // Number of ranges
            &cbv_table // Pointer to array of ranges
        ); 

        // A root signature is an array of root parameters.
        CD3DX12_ROOT_SIGNATURE_DESC root_sig_desc{
            1, 
            slot_root_parameter, 
            0, 
            nullptr, 
            D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT
        };
        // create a root signature with a single slot which points to a 
        // descriptor range consisting of a single constant buffer.
        Microsoft::WRL::ComPtr<ID3DBlob> serialized_root_sig{};
        Microsoft::WRL::ComPtr<ID3DBlob> error_blob{};
        HRESULT hr = D3D12SerializeRootSignature(
            &root_sig_desc, 
            D3D_ROOT_SIGNATURE_VERSION_1,
            serialized_root_sig.GetAddressOf(), 
            error_blob.GetAddressOf()
        );
        ThrowIfFailedGfxErrBlob(hr, error_blob.Get());

        ThrowIfFailedGfx(
            GetDevice(graphics)->CreateRootSignature(
                0,
                serialized_root_sig->GetBufferPointer(),
                serialized_root_sig->GetBufferSize(),
                IID_PPV_ARGS(&_root_signature)
            )
        );
    }

    // ==================== Build Shaders And Input Layout ====================
    {
        Microsoft::WRL::ComPtr<ID3DBlob> mvs_byte_code = D3DUtil::CompileShader(L"Engine\\Assets\\Shaders\\basic.hlsl", nullptr, "VS", "vs_5_0");
        Microsoft::WRL::ComPtr<ID3DBlob> mps_byte_code = D3DUtil::CompileShader(L"Engine\\Assets\\Shaders\\basic.hlsl", nullptr, "PS", "ps_5_0");
        // Microsoft::WRL::ComPtr<ID3DBlob> mvs_byte_code = D3DUtil::LoadBinary(L"Engine\\Assets\\Shaders\\basic_vs.cso");
        // Microsoft::WRL::ComPtr<ID3DBlob> mps_byte_code = D3DUtil::LoadBinary(L"Engine\\Assets\\Shaders\\basic_ps.cso");

        D3D12_INPUT_ELEMENT_DESC input_layout [] {
            {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
            {"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0}
        };
    }
}

void Box::Update() noexcept {
    const float theta = 1.5f*DirectX::XM_PI;
    const float phi = DirectX::XM_PIDIV4;
    const float radius = 5.0f;

    DirectX::XMFLOAT4X4 m_world = MathHelper::Identity4x4();
    DirectX::XMFLOAT4X4 m_view = MathHelper::Identity4x4();
    DirectX::XMFLOAT4X4 m_proj = MathHelper::Identity4x4();

    // Convert Spherical to Cartesian coordinates.
    const float x = radius * sinf(phi) * cosf(theta);
    const float z = radius * sinf(phi) * sinf(theta);
    const float y = radius * cosf(phi); 

    // Build the view matrix.
    DirectX::XMVECTOR pos = DirectX::XMVectorSet(x, y, z, 1.0f);
    DirectX::XMVECTOR target = DirectX::XMVectorZero();
    DirectX::XMVECTOR up = DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);

    DirectX::XMMATRIX view = DirectX::XMMatrixLookAtLH(pos, target, up);
    DirectX::XMStoreFloat4x4(&m_view, view);
    
    DirectX::XMMATRIX world = DirectX::XMLoadFloat4x4(&m_world);
    DirectX::XMMATRIX proj = DirectX::XMLoadFloat4x4(&m_proj);
    DirectX::XMMATRIX world_view_proj = world*view*proj;

	// Update the constant buffer with the latest worldViewProj matrix.
	ObjectConstants obj_constants{};
    DirectX::XMStoreFloat4x4(&obj_constants.world_view_proj, DirectX::XMMatrixTranspose(world_view_proj));
    _object_cbuff->CopyData(0, obj_constants);
}

void Box::Bind(Graphics &graphics) const noexcept {
    D3D12_VERTEX_BUFFER_VIEW vertex_buffers[1]{ _vertex_buffer_view };
    GetCommandList(graphics)->IASetVertexBuffers(0, 1, vertex_buffers);

    D3D12_INDEX_BUFFER_VIEW index_buffers[1]{ _index_buffer_view };
    GetCommandList(graphics)->IASetIndexBuffer(index_buffers);

    GetCommandList(graphics)->SetGraphicsRootSignature(_root_signature.Get());
    
    ID3D12DescriptorHeap* descriptor_heaps[1]{ _cbv_heap.Get() };
    GetCommandList(graphics)->SetDescriptorHeaps(_countof(descriptor_heaps), descriptor_heaps);

    GetCommandList(graphics)->SetGraphicsRootDescriptorTable(0, _cbv_heap->GetGPUDescriptorHandleForHeapStart());
}

void Box::Draw(Graphics &graphics) const noexcept {
    GetCommandList(graphics)->DrawIndexedInstanced(_num_indices, 1, 0, 0, 0);
}
