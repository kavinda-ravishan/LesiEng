#include <DirectXMath.h>
#include <DirectXColors.h>
#include <directx/d3d12.h>
#include <LesiEng/Graphics/dxgi.hpp>
#include <directx/d3dx12.h>
#include <D3Dcompiler.h>
#include <LesiEng/Core/logger.hpp>
#include <LesiEng/Graphics/graphics_except.hpp>
#include <LesiEng/Utils/d3d_utils.hpp>
#include <LesiEng/Utils/geometry_generator.hpp>
#include <LesiEng/Utils/upload_buffer.hpp>
#include <LesiEng/App/render_item.hpp>
#include <LesiEng/App/frame_resource.hpp>
#include <LesiEng/App/scene.hpp>

Scene::Scene(Graphics &graphics, const UINT num_frames_in_flight) {
    Logger::Log("Scene initializing");

    // ==================== Build Geometries ====================
    {
        // use VertexColor until texture impl
        using Vertex = lesi_geo_gen::VertexColor;
        // using Vertex = lesi_geo_gen::MeshData::Vertex;
        using index_t = lesi_geo_gen::MeshData::index_t;

        _input_layout = lesi_geo_gen::GetD3DVertexLayout<Vertex>();

        const lesi_geo_gen::MeshData box = lesi_geo_gen::CreateBox(1.5f, 0.5f, 1.5f, 3);
        const lesi_geo_gen::MeshData grid = lesi_geo_gen::CreateGrid(20.0f, 30.0f, 60, 40);
        const lesi_geo_gen::MeshData sphere = lesi_geo_gen::CreateSphere(0.5f, 20, 20);
	    // const lesi_geo_gen::MeshData cylinder = lesi_geo_gen::CreateCylinder(0.5f, 0.3f, 3.0f, 20, 20);

        const auto total_vertex_count = 
            box.vertices.size() +
            grid.vertices.size() +
            sphere.vertices.size();

        std::vector<Vertex> vertices(total_vertex_count);
        UINT k{0};
        for(size_t i=0; i<box.vertices.size(); ++i, ++k) {
            vertices[k].position = box.vertices[i].position;
            vertices[k].color = DirectX::XMFLOAT4(DirectX::Colors::DarkGreen);
        }

        for(size_t i=0; i<grid.vertices.size(); ++i, ++k) {
            vertices[k].position = grid.vertices[i].position;
            vertices[k].color = DirectX::XMFLOAT4(DirectX::Colors::ForestGreen);
        }

        for(size_t i=0; i<sphere.vertices.size(); ++i, ++k) {
            vertices[k].position = sphere.vertices[i].position;
            vertices[k].color = DirectX::XMFLOAT4(DirectX::Colors::Crimson);
        }

        std::vector<index_t> indices{};
        indices.insert(indices.end(), std::begin(box.indices), std::end(box.indices));
        indices.insert(indices.end(), std::begin(grid.indices), std::end(grid.indices));
        indices.insert(indices.end(), std::begin(sphere.indices), std::end(sphere.indices));

        const UINT64 vb_byte_size{static_cast<UINT>(vertices.size()) * sizeof(Vertex)};
        const UINT ib_byte_size{static_cast<UINT>(indices.size()) * static_cast<UINT>(sizeof(index_t))};

        _scene_geo = std::make_shared<lesi_d3d_utils::MeshGeometry>();
        _scene_geo->name = "scene_geo";
        _scene_geo->vertex_byte_stride = sizeof(Vertex);
        _scene_geo->vertex_buffer_byte_size = vb_byte_size;
        _scene_geo->index_format = lesi_geo_gen::dxgi_index_format<index_t>;
        _scene_geo->index_buffer_byte_size = ib_byte_size;

        _scene_geo->vertex_buffer_gpu = lesi_d3d_utils::CreateDefaultBuffer(
            GetDevice(graphics),
            GetCommandList(graphics), 
            vertices.data(), 
            vb_byte_size, 
            _scene_geo->vertex_buffer_uploader, 
            D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER
        );

        _scene_geo->index_buffer_gpu = lesi_d3d_utils::CreateDefaultBuffer(
            GetDevice(graphics),
            GetCommandList(graphics), 
            indices.data(), 
            ib_byte_size, 
            _scene_geo->index_buffer_uploader, 
            D3D12_RESOURCE_STATE_INDEX_BUFFER
        );

        // Cache the vertex offsets to each object in the concatenated vertex buffer.
        const UINT box_vertex_offset = 0;
        const UINT grid_vertex_offset = static_cast<UINT>(box.vertices.size());
        const UINT sphere_vertex_offset = grid_vertex_offset + static_cast<UINT>(grid.vertices.size());

        // Cache the starting index for each object in the concatenated index buffer.
        const UINT box_index_offset = 0;
        const UINT grid_index_offset = static_cast<UINT>(box.indices.size());
        const UINT sphere_index_offset = grid_index_offset + static_cast<UINT>(grid.indices.size());

        lesi_d3d_utils::SubmeshGeometry box_submesh{};
        box_submesh.index_count = static_cast<UINT>(box.indices.size());
        box_submesh.base_vertex_location = box_vertex_offset;
        box_submesh.start_index_location = box_index_offset;
        box_submesh.primitive_type = _primitive_topology;

        lesi_d3d_utils::SubmeshGeometry grid_submesh{};
        grid_submesh.index_count = static_cast<UINT>(grid.indices.size());
        grid_submesh.base_vertex_location = grid_vertex_offset;
        grid_submesh.start_index_location = grid_index_offset;
        grid_submesh.primitive_type = _primitive_topology;

        lesi_d3d_utils::SubmeshGeometry sphere_submesh{};
        sphere_submesh.index_count = static_cast<UINT>(sphere.indices.size());
        sphere_submesh.base_vertex_location = sphere_vertex_offset;
        sphere_submesh.start_index_location = sphere_index_offset;
        sphere_submesh.primitive_type = _primitive_topology;

        _scene_geo->draw_args[_box_submesh_name] = box_submesh;
        _scene_geo->draw_args[_grid_submesh_name] = grid_submesh;
        _scene_geo->draw_args[_sphere_submesh_name] = sphere_submesh;
    }

    // ==================== Build Render Items ====================
    {
        UINT obj_cb_index = 0;

        auto box = std::make_unique<RenderItem>(num_frames_in_flight);
        box->geo = _scene_geo;
        box->submesh_ptr = &_scene_geo->draw_args[_box_submesh_name];
        box->obj_cb_index = obj_cb_index++;
        DirectX::XMStoreFloat4x4(&box->world, DirectX::XMMatrixScaling(2.0f, 2.0f, 2.0f) * DirectX::XMMatrixTranslation(0.0f, 0.5f, 0.0f));
        _render_items.push_back(std::move(box));

        auto grid = std::make_unique<RenderItem>(num_frames_in_flight);
        grid->geo = _scene_geo;
        grid->submesh_ptr = &_scene_geo->draw_args[_grid_submesh_name];
        grid->obj_cb_index = obj_cb_index++;
        grid->world = lesi_d3d_math::Identity4x4();
        _render_items.push_back(std::move(grid));

        for(int i = 0; i < 5; ++i)
        {
            auto left_sphere = std::make_unique<RenderItem>(num_frames_in_flight);
            auto right_sphere = std::make_unique<RenderItem>(num_frames_in_flight);

            DirectX::XMMATRIX left_sphere_world = DirectX::XMMatrixTranslation(-5.0f, 3.5f, -10.0f + i*5.0f);
            DirectX::XMMATRIX right_sphere_world = DirectX::XMMatrixTranslation(+5.0f, 3.5f, -10.0f + i*5.0f);

            left_sphere->geo = _scene_geo;
            left_sphere->submesh_ptr = &_scene_geo->draw_args[_sphere_submesh_name];
            left_sphere->obj_cb_index = obj_cb_index++;
            DirectX::XMStoreFloat4x4(&left_sphere->world, left_sphere_world);

            right_sphere->geo = _scene_geo;
            right_sphere->submesh_ptr = &_scene_geo->draw_args[_sphere_submesh_name];
            right_sphere->obj_cb_index = obj_cb_index++;
            DirectX::XMStoreFloat4x4(&right_sphere->world, right_sphere_world);

            _render_items.push_back(std::move(left_sphere));
		    _render_items.push_back(std::move(right_sphere));
        }
    }
    
    // ==================== Build Frame Resources ====================
    {
        for(UINT i=0; i<num_frames_in_flight; ++i) {
            auto frame_resource = std::make_unique<FrameResource>(GetDevice(graphics), 1u, static_cast<UINT>(_render_items.size()));
            _frame_resources.push_back(std::move(frame_resource));
        }
    }

    // ==================== CBV info ====================
    {
        // Need a CBV descriptor for each object for each frame resource.
        _num_obj_cdvs = _frame_resources.size() * _render_items.size();
        // one per frame
        _num_pass_cdvs = _frame_resources.size();
        _num_cdvs = _num_obj_cdvs + _num_pass_cdvs;
        _pass_cbv_offset = _num_obj_cdvs;
    }

    // ==================== Build Descriptor Heaps ====================
    {
        _cbv_srv_uav_descriptor_size = GetDevice(graphics)->GetDescriptorHandleIncrementSize(
            D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV
        );

        D3D12_DESCRIPTOR_HEAP_DESC cbv_heap_desc{};
        cbv_heap_desc.NumDescriptors = _num_cdvs;
        cbv_heap_desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
        cbv_heap_desc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;
        cbv_heap_desc.NodeMask = 0;

        GetDevice(graphics)->CreateDescriptorHeap(
            &cbv_heap_desc,
            IID_PPV_ARGS(&_cbv_heap)
        );
    }
    
    // ==================== Build Constant Buffer Views ====================
    {
        std::vector<D3D12_CONSTANT_BUFFER_VIEW_DESC> cbv_desc_arr(_num_cdvs);
        UINT k{0};
        // Constant buffer to store the constants.

        // object cbuff
        for(size_t frame_index = 0; frame_index < _frame_resources.size(); ++frame_index) {
            
            const auto& object_cbuff = _frame_resources[frame_index]->object_cbuff;
            
            for(size_t item_index=0; item_index<_render_items.size(); ++item_index, ++k) {
                cbv_desc_arr[k].BufferLocation = object_cbuff->GetGPUVirtualAddress(item_index);
                cbv_desc_arr[k].SizeInBytes = object_cbuff->GetElementByteSize();
            }
        }
        
        // pass cbuff
        for(size_t frame_index=0; frame_index<_frame_resources.size(); ++frame_index, ++k) {
            const auto& pass_cbuff = _frame_resources[frame_index]->pass_cbuff;
            
            cbv_desc_arr[k].BufferLocation = pass_cbuff->GetGPUVirtualAddress(0);
            cbv_desc_arr[k].SizeInBytes = pass_cbuff->GetElementByteSize();
        }

        // add to the heap
        CD3DX12_CPU_DESCRIPTOR_HANDLE handle(
            _cbv_heap->GetCPUDescriptorHandleForHeapStart()
        );

        for(const auto desc : cbv_desc_arr) {

            GetDevice(graphics)->CreateConstantBufferView(
                &desc,
                handle
            );

            handle.Offset(1, _cbv_srv_uav_descriptor_size);
        }
    }
    
    // ==================== Build Root Signature ====================
    {
        // Create a single descriptor table of CBVs.
        CD3DX12_DESCRIPTOR_RANGE cbv_obj_table[1]{};
        cbv_obj_table[0].Init(
            D3D12_DESCRIPTOR_RANGE_TYPE_CBV, 
            1, // Number of descriptors in table
            0  // base shader register arguments are bound to for this root (start from register(b0))
        );

        CD3DX12_DESCRIPTOR_RANGE cbv_pass_table[1]{};
        cbv_pass_table[0].Init(
            D3D12_DESCRIPTOR_RANGE_TYPE_CBV, 
            1, // Number of descriptors in table
            1  // base shader register arguments are bound to for this root (start from register(b1))
        );


        // Root parameter can be a table, root descriptor or root constants.
        CD3DX12_ROOT_PARAMETER slot_root_parameter[2]{};

        slot_root_parameter[0].InitAsDescriptorTable(
            std::size(cbv_obj_table), // Number of ranges
            cbv_obj_table,                // Pointer to array of ranges
            D3D12_SHADER_VISIBILITY_VERTEX
        );
        slot_root_parameter[1].InitAsDescriptorTable(
            std::size(cbv_pass_table), // Number of ranges
            cbv_pass_table,            // Pointer to array of ranges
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

    // ==================== Build Shaders ====================
    {
        _vs_byte_code = lesi_d3d_utils::CompileShader(L"Engine\\Assets\\Shaders\\basic.hlsl", nullptr, "VS", "vs_5_0");
        _ps_byte_code = lesi_d3d_utils::CompileShader(L"Engine\\Assets\\Shaders\\basic.hlsl", nullptr, "PS", "ps_5_0");
        // _vs_byte_code = lesi_d3d_utils::LoadCompiledShader(L"Engine\\Assets\\Shaders\\basic_vs.cso");
        // _ps_byte_code = lesi_d3d_utils::LoadCompiledShader(L"Engine\\Assets\\Shaders\\basic_ps.cso");
    }

    // ==================== Build PSO (PIPELINE STATE OBJECT) ====================
    {
        BuildPSO(graphics);
    }
}

Scene::~Scene() {
    Logger::Log("Scene destroyed");
}

void Scene::BuildPSO(Graphics &graphics, const bool wireframe) {
    D3D12_GRAPHICS_PIPELINE_STATE_DESC pso_desc{};
    ZeroMemory(&pso_desc, sizeof(D3D12_GRAPHICS_PIPELINE_STATE_DESC));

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
    pso_desc.PrimitiveTopologyType = _primitive_topology_type;
    pso_desc.NumRenderTargets = 1;
    pso_desc.RTVFormats[0] = GetBackBufferFormat(graphics);
    pso_desc.SampleDesc.Count = Get4XMsaaState(graphics) ? 4 : 1;
    pso_desc.SampleDesc.Quality = Get4XMsaaState(graphics) ? (Get4XMsaaQuality(graphics) - 1) : 0;
    pso_desc.DSVFormat = GetDepthStencilFormat(graphics);

    // Keep old PSOs alive until all in-flight frames have finished using them.
    _pso.push({});
    if(_pso.size() > _frame_resources.size()) _pso.pop();
    ThrowIfFailedGfx(GetDevice(graphics)->CreateGraphicsPipelineState(&pso_desc, IID_PPV_ARGS(&_pso.back())));
}

void Scene::OnResize(const float aspect_ratio) noexcept {
    DirectX::XMMATRIX proj =
        DirectX::XMMatrixPerspectiveFovLH(
            DirectX::XM_PIDIV4,
            aspect_ratio,
            1.0f,
            1000.0f
        );
    
    DirectX::XMStoreFloat4x4(&_proj, proj);
}

void Scene::UpdateCamera(const float theta, const float phi, const float radius) noexcept {
    // Convert Spherical to Cartesian coordinates (Camera position)
    const float x = radius * sinf(phi) * cosf(theta);
    const float z = radius * sinf(phi) * sinf(theta);
    const float y = radius * cosf(phi);

    DirectX::XMVECTOR pos = DirectX::XMVectorSet(x, y, z, 1.0f);
    DirectX::XMVECTOR target = DirectX::XMVectorZero();
    DirectX::XMVECTOR up = DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);

    DirectX::XMMATRIX view = DirectX::XMMatrixLookAtLH(pos, target, up);
    DirectX::XMStoreFloat4x4(&_view, view);
}

void Scene::UpdateObjectCBs() noexcept {
    const auto& object_cbuff = _curr_frame_resource->object_cbuff;
    for(auto& render_item : _render_items) {

        if(render_item->num_frames_dirty > 0) {
            ObjectConstants obj_constants{};
            DirectX::XMMATRIX world = DirectX::XMLoadFloat4x4(&render_item->world);
            DirectX::XMStoreFloat4x4(&obj_constants.world, DirectX::XMMatrixTranspose(world));
            object_cbuff->CopyData(render_item->obj_cb_index, obj_constants);

            render_item->num_frames_dirty--;
        }
    }
}

void Scene::UpdateMainPassCB() noexcept {
    DirectX::XMMATRIX proj = DirectX::XMLoadFloat4x4(&_proj);
    DirectX::XMMATRIX view = DirectX::XMLoadFloat4x4(&_view);
    DirectX::XMMATRIX view_proj = view * proj;

    PassConstants pass_constants{};
    DirectX::XMStoreFloat4x4(&pass_constants.view_proj, DirectX::XMMatrixTranspose(view_proj));
    const auto& pass_cbuff = _curr_frame_resource->pass_cbuff;
    pass_cbuff->CopyData(0, pass_constants);
}

void Scene::Update(const float theta, const float phi, const float radius) noexcept {
    UpdateCamera(theta, phi, radius);

    // Cycle through the circular frame resource array.
    _curr_frame_resource_index = (_curr_frame_resource_index + 1) % _frame_resources.size();
    _curr_frame_resource = _frame_resources[_curr_frame_resource_index].get();

    UpdateObjectCBs();
    UpdateMainPassCB();
}

void Scene::Bind(Graphics& graphics) const noexcept {
    auto cmd_lst = GetCommandList(graphics);

    cmd_lst->SetPipelineState(_pso.back().Get());

    D3D12_VERTEX_BUFFER_VIEW vertex_buffer_views[]{ _scene_geo->VertexBufferView() };
    cmd_lst->IASetVertexBuffers(0, std::size(vertex_buffer_views), vertex_buffer_views);

    D3D12_INDEX_BUFFER_VIEW index_buffer_view = _scene_geo->IndexBufferView();
    cmd_lst->IASetIndexBuffer(&index_buffer_view);

    cmd_lst->SetGraphicsRootSignature(_root_signature.Get());
    
    ID3D12DescriptorHeap* descriptor_heaps[]{ _cbv_heap.Get() };
    cmd_lst->SetDescriptorHeaps(std::size(descriptor_heaps), descriptor_heaps);

    const UINT pass_cbv_index = _pass_cbv_offset + _curr_frame_resource_index;
    CD3DX12_GPU_DESCRIPTOR_HANDLE handle(
        _cbv_heap->GetGPUDescriptorHandleForHeapStart(), 
        pass_cbv_index, 
        _cbv_srv_uav_descriptor_size
    );
    // pass cbuff (b1)
    cmd_lst->SetGraphicsRootDescriptorTable(1, handle);
}

void Scene::Draw(Graphics& graphics) const noexcept {
    auto cmd_lst = GetCommandList(graphics);

    for(const auto& render_item : _render_items) {
        // bind obj cbuff
        const UINT obj_cbv_Index = (_curr_frame_resource_index * _render_items.size()) + render_item->obj_cb_index;
        CD3DX12_GPU_DESCRIPTOR_HANDLE handle(
            _cbv_heap->GetGPUDescriptorHandleForHeapStart(), 
            obj_cbv_Index, 
            _cbv_srv_uav_descriptor_size
        );
        // object cbuff (b0)
        cmd_lst->SetGraphicsRootDescriptorTable(0, handle);

        // draw
        const auto* const submesh = render_item->submesh_ptr;
        cmd_lst->IASetPrimitiveTopology(submesh->primitive_type);
        cmd_lst->DrawIndexedInstanced(submesh->index_count, 1, submesh->start_index_location, submesh->base_vertex_location, 0);
    }
}
