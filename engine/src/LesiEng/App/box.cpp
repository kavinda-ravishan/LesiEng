#include <DirectXMath.h>
#include <DirectXColors.h>
#include <directx/d3d12.h>
#include <LesiEng/Graphics/dxgi.hpp>
#include <directx/d3dx12.h>
#include <D3Dcompiler.h>
#include <LesiEng/Graphics/graphics_except.hpp>
#include <LesiEng/Utils/d3d_utils.hpp>
#include <LesiEng/App/box.hpp>

Box::Box(Graphics &graphics) {
    // ==================== Build Box Geometry ====================
    {
        struct Vertex {
            DirectX::XMFLOAT3 pos;
            DirectX::XMFLOAT4 color;
        };

        std::vector<Vertex> vertices {
            { DirectX::XMFLOAT3(-1.0f, -1.0f, -1.0f), DirectX::XMFLOAT4(DirectX::Colors::White) },
            { DirectX::XMFLOAT3(-1.0f, +1.0f, -1.0f), DirectX::XMFLOAT4(DirectX::Colors::Black) },
            { DirectX::XMFLOAT3(+1.0f, +1.0f, -1.0f), DirectX::XMFLOAT4(DirectX::Colors::Red) },
            { DirectX::XMFLOAT3(+1.0f, -1.0f, -1.0f), DirectX::XMFLOAT4(DirectX::Colors::Green) },
            { DirectX::XMFLOAT3(-1.0f, -1.0f, +1.0f), DirectX::XMFLOAT4(DirectX::Colors::Blue) },
            { DirectX::XMFLOAT3(-1.0f, +1.0f, +1.0f), DirectX::XMFLOAT4(DirectX::Colors::Yellow) },
            { DirectX::XMFLOAT3(+1.0f, +1.0f, +1.0f), DirectX::XMFLOAT4(DirectX::Colors::Cyan) },
            { DirectX::XMFLOAT3(+1.0f, -1.0f, +1.0f), DirectX::XMFLOAT4(DirectX::Colors::Magenta) }
        };

        std::vector<std::uint16_t> indices {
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

        const UINT64 vb_byte_size{static_cast<UINT>(vertices.size()) * sizeof(Vertex)};
        const UINT ib_byte_size{static_cast<UINT>(indices.size()) * static_cast<UINT>(sizeof(std::uint16_t))};

        _box_geo = std::make_unique<lesi_d3d_utils::MeshGeometry>();
        _box_geo->name = "box_geo";

        ThrowIfFailedGfx(D3DCreateBlob(vb_byte_size, &_box_geo->vertex_buffer_cpu));
        CopyMemory(_box_geo->vertex_buffer_cpu->GetBufferPointer(), vertices.data(), vb_byte_size);

        ThrowIfFailedGfx(D3DCreateBlob(ib_byte_size, &_box_geo->index_buffer_cpu));
        CopyMemory(_box_geo->index_buffer_cpu->GetBufferPointer(), indices.data(), ib_byte_size);

        _box_geo->vertex_buffer_gpu = lesi_d3d_utils::CreateDefaultBuffer(
            GetDevice(graphics),
            GetCommandList(graphics), 
            vertices.data(), 
            vb_byte_size, 
            _box_geo->vertex_buffer_uploader, 
            D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER
        );

        _box_geo->index_buffer_gpu = lesi_d3d_utils::CreateDefaultBuffer(
            GetDevice(graphics),
            GetCommandList(graphics), 
            indices.data(), 
            ib_byte_size, 
            _box_geo->index_buffer_uploader, 
            D3D12_RESOURCE_STATE_INDEX_BUFFER
        );

        _box_geo->vertex_byte_stride = sizeof(Vertex);
        _box_geo->vertex_buffer_byte_size = vb_byte_size;
        _box_geo->index_format = DXGI_FORMAT_R16_UINT;
        _box_geo->index_buffer_byte_size = ib_byte_size;

        lesi_d3d_utils::SubmeshGeometry submesh{};
        submesh.index_count = static_cast<UINT>(indices.size());
        submesh.start_index_location = 0;
        submesh.base_vertex_location = 0;

        _box_geo->draw_args[_box_submesh_name] = submesh;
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
    }
    
    // ==================== Build Constant Buffers ====================
    {
        // Constant buffer to store the constants of 1 object.
        _object_cbuff = std::make_unique<lesi_d3d_utils::UploadBuffer<ObjectConstants>>(GetDevice(graphics), 1, true);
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
        // Create a single descriptor table of CBVs.
        CD3DX12_DESCRIPTOR_RANGE cbv_table[1]{};
        cbv_table[0].Init(
            D3D12_DESCRIPTOR_RANGE_TYPE_CBV, 
            1, // Number of descriptors in table
            0  // base shader register arguments are bound to for this root (start from register(b0))
        );

        // Root parameter can be a table, root descriptor or root constants.
        CD3DX12_ROOT_PARAMETER slot_root_parameter[1]{};
        slot_root_parameter[0].InitAsDescriptorTable(
            std::size(cbv_table), // Number of ranges
            cbv_table,            // Pointer to array of ranges
            D3D12_SHADER_VISIBILITY_VERTEX
        ); 

        // A root signature is an array of root parameters.
        CD3DX12_ROOT_SIGNATURE_DESC root_sig_desc{
            std::size(slot_root_parameter), 
            slot_root_parameter, 
            0,       // number of static samplers
            nullptr, // static samplers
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
        _vs_byte_code = lesi_d3d_utils::CompileShader(L"Engine\\Assets\\Shaders\\basic.hlsl", nullptr, "VS", "vs_5_0");
        _ps_byte_code = lesi_d3d_utils::CompileShader(L"Engine\\Assets\\Shaders\\basic.hlsl", nullptr, "PS", "ps_5_0");
        // _vs_byte_code = lesi_d3d_utils::LoadBinary(L"Engine\\Assets\\Shaders\\basic_vs.cso");
        // _ps_byte_code = lesi_d3d_utils::LoadBinary(L"Engine\\Assets\\Shaders\\basic_ps.cso");
    }

    // ==================== Build PSO (PIPELINE STATE OBJECT) ====================
    {
        BuildPSO(graphics);
    }
}

void Box::BuildPSO(Graphics &graphics, const bool wireframe) {
    D3D12_GRAPHICS_PIPELINE_STATE_DESC pso_desc{};
    ZeroMemory(&pso_desc, sizeof(D3D12_GRAPHICS_PIPELINE_STATE_DESC));

    _input_layout = {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
        {"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0}
    };

    pso_desc.InputLayout = { _input_layout.data(), (UINT)_input_layout.size() };
    pso_desc.pRootSignature = _root_signature.Get();
    pso_desc.VS = 
    { 
        reinterpret_cast<BYTE*>(_vs_byte_code->GetBufferPointer()), 
        _vs_byte_code->GetBufferSize() 
    };
    pso_desc.PS = 
    { 
        reinterpret_cast<BYTE*>(_ps_byte_code->GetBufferPointer()), 
        _ps_byte_code->GetBufferSize() 
    };
    
    pso_desc.RasterizerState = CD3DX12_RASTERIZER_DESC(D3D12_DEFAULT);
    pso_desc.RasterizerState.FillMode = wireframe ? D3D12_FILL_MODE_WIREFRAME : D3D12_FILL_MODE_SOLID;
    pso_desc.RasterizerState.CullMode = wireframe ? D3D12_CULL_MODE_NONE : D3D12_CULL_MODE_BACK;

    pso_desc.BlendState = CD3DX12_BLEND_DESC(D3D12_DEFAULT);
    pso_desc.DepthStencilState = CD3DX12_DEPTH_STENCIL_DESC(D3D12_DEFAULT);
    pso_desc.SampleMask = UINT_MAX;
    pso_desc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
    pso_desc.NumRenderTargets = 1;
    pso_desc.RTVFormats[0] = GetBackBufferFormat(graphics);
    pso_desc.SampleDesc.Count = Get4XMsaaState(graphics) ? 4 : 1;
    pso_desc.SampleDesc.Quality = Get4XMsaaState(graphics) ? (Get4XMsaaQuality(graphics) - 1) : 0;
    pso_desc.DSVFormat = GetDepthStencilFormat(graphics);
    ThrowIfFailedGfx(GetDevice(graphics)->CreateGraphicsPipelineState(&pso_desc, IID_PPV_ARGS(&_pso)));
}

void Box::Update(const float aspect_ratio, const float theta, const float phi, const float radius) noexcept {
    // Convert Spherical to Cartesian coordinates (Camera position)
    const float x = radius * sinf(phi) * cosf(theta);
    const float z = radius * sinf(phi) * sinf(theta);
    const float y = radius * cosf(phi);

    DirectX::XMVECTOR pos = DirectX::XMVectorSet(x, y, z, 1.0f);
    DirectX::XMVECTOR target = DirectX::XMVectorZero();
    DirectX::XMVECTOR up = DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);

    DirectX::XMMATRIX world = DirectX::XMMatrixIdentity();
    DirectX::XMMATRIX view = DirectX::XMMatrixLookAtLH(pos, target, up);
    DirectX::XMMATRIX proj =
        DirectX::XMMatrixPerspectiveFovLH(
            DirectX::XM_PIDIV4,
            aspect_ratio,
            1.0f,
            1000.0f
        );

    DirectX::XMMATRIX world_view_proj = world * view * proj;

    ObjectConstants obj_constants{};
    DirectX::XMStoreFloat4x4(
        &obj_constants.world_view_proj,
        DirectX::XMMatrixTranspose(world_view_proj)
    );

    _object_cbuff->CopyData(0, obj_constants);
}

void Box::Bind(Graphics& graphics) const noexcept {
    auto cmd_lst = GetCommandList(graphics);


    cmd_lst->SetPipelineState(_pso.Get());


    cmd_lst->SetGraphicsRootSignature(_root_signature.Get());
    
    ID3D12DescriptorHeap* descriptor_heaps[]{ _cbv_heap.Get() };
    cmd_lst->SetDescriptorHeaps(std::size(descriptor_heaps), descriptor_heaps);

    cmd_lst->SetGraphicsRootDescriptorTable(0, _cbv_heap->GetGPUDescriptorHandleForHeapStart());


    D3D12_VERTEX_BUFFER_VIEW vertex_buffers[]{ _box_geo->VertexBufferView() };
    cmd_lst->IASetVertexBuffers(0, std::size(vertex_buffers), vertex_buffers);

    D3D12_INDEX_BUFFER_VIEW index_buffer_view = _box_geo->IndexBufferView();
    cmd_lst->IASetIndexBuffer(&index_buffer_view);

    cmd_lst->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
}

void Box::Draw(Graphics& graphics) const noexcept {
    GetCommandList(graphics)->DrawIndexedInstanced(_box_geo->draw_args[_box_submesh_name].index_count, 1, 0, 0, 0);
}
