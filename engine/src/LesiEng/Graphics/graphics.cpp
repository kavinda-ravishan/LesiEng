#include <directx/d3dx12.h>
#include <cassert>
#include <vector>
#include <LesiEng/Core/logger.hpp>
#include <LesiEng/Graphics/Utils.hpp>
#include <LesiEng/Graphics/graphics.hpp>

static void CALLBACK InfoQueuCallback(
    D3D12_MESSAGE_CATEGORY category,
    D3D12_MESSAGE_SEVERITY severity,
    D3D12_MESSAGE_ID id,
    LPCSTR description,
    void* context)
{
    Logger::Level log_level;
    switch (severity)
    {
    case D3D12_MESSAGE_SEVERITY_CORRUPTION:
    case D3D12_MESSAGE_SEVERITY_ERROR:
        log_level = Logger::Level::Error;
        break;
    case D3D12_MESSAGE_SEVERITY_WARNING:
        log_level = Logger::Level::Warn;
        break;
    case D3D12_MESSAGE_SEVERITY_INFO:
    case D3D12_MESSAGE_SEVERITY_MESSAGE:
    default:
        log_level = Logger::Level::Info;
        break;
    }

    Logger::Log("[D3D12] " + std::string(description), log_level);
}

Graphics::Graphics(const int client_width, const int client_height, const void* const window_handle)
    : _client_width(client_width), _client_height(client_height), _window_handle(window_handle)
{
    Logger::Log("Graphics initializing");

    // ==================== Create Factory ====================
    UINT dxgi_factory_flags{0};

#ifndef NDEBUG
    Microsoft::WRL::ComPtr<ID3D12Debug> debug_controller;
    if (
        SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&debug_controller)))
    ) {
        debug_controller->EnableDebugLayer();
        dxgi_factory_flags |= DXGI_CREATE_FACTORY_DEBUG;

        Logger::Log("Graphics debug layer enabled");
    } else {
        Logger::Log("Failed to get debug interface (failed to enable debug layer)", Logger::Level::Warn);
    }
#endif // !NDEBUG
    
    ThrowIfFailedGfx(
        CreateDXGIFactory2(dxgi_factory_flags, IID_PPV_ARGS(&_factory))
    );

#if FALSE
    LogAdapters();
#endif

    // ==================== Create Device ====================
    Microsoft::WRL::ComPtr<IDXGIAdapter1> adapter{};
    {
        Microsoft::WRL::ComPtr<IDXGIAdapter1> candidate_adapter{};
        for (UINT i = 0;
            _factory->EnumAdapterByGpuPreference(
                i, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, IID_PPV_ARGS(&candidate_adapter)
            ) 
            != DXGI_ERROR_NOT_FOUND; ++i)
        {
            DXGI_ADAPTER_DESC1 desc{};
            candidate_adapter->GetDesc1(&desc);
            if (desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) continue;

            if (SUCCEEDED(D3D12CreateDevice(
                    candidate_adapter.Get(),
                    _feature_level,
                    __uuidof(ID3D12Device),
                    nullptr)))
            {
                adapter = candidate_adapter;
                break;
            }
    
        }
    }

    if(adapter) {
        Logger::Log("Using hardware adapter");
        ThrowIfFailedGfx(
            D3D12CreateDevice(
                adapter.Get(),
                _feature_level,
                IID_PPV_ARGS(&_device)
            )
        );
    } else {
        Logger::Log("Failed to create hardware adapter falling back to WARP", Logger::Level::Warn);
        ThrowIfFailedGfx(_factory->EnumWarpAdapter(IID_PPV_ARGS(&adapter)));
        ThrowIfFailedGfx(
            D3D12CreateDevice(
                adapter.Get(),
                _feature_level,
                IID_PPV_ARGS(&_device)
            )
        );
    }

    LogAdapter(adapter.Get());
    LogFeatureLevelSupport();

    // ==================== D3D12 Info Queue ====================
#ifndef NDEBUG
    Microsoft::WRL::ComPtr<ID3D12InfoQueue1> d3d12_info_queue{};
    ThrowIfFailedGfx(
        _device.As(&d3d12_info_queue)
    );

    DWORD cookie = 0;
    ThrowIfFailedGfx(
        d3d12_info_queue->RegisterMessageCallback(
            InfoQueuCallback,
            D3D12_MESSAGE_CALLBACK_FLAG_NONE,
            nullptr,
            &cookie
        )
    );

    ThrowIfFailedGfx(
        d3d12_info_queue->SetBreakOnSeverity(
            D3D12_MESSAGE_SEVERITY_WARNING, 
            TRUE
        )
    );

    ThrowIfFailedGfx(
        d3d12_info_queue->SetBreakOnSeverity(
            D3D12_MESSAGE_SEVERITY_ERROR, 
            TRUE
        )
    );

    ThrowIfFailedGfx(
        d3d12_info_queue->SetBreakOnSeverity(
            D3D12_MESSAGE_SEVERITY_CORRUPTION, 
            TRUE
        )
    );
#endif // !NDEBUG

    // ==================== Create Fence ====================
    _device->CreateFence(
        0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&_fence)
    );

    // ==================== Get Descriptor Sizes ====================
    _rtv_descriptor_size = _device->GetDescriptorHandleIncrementSize(
    D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
    _dsv_descriptor_size = _device->GetDescriptorHandleIncrementSize(
    D3D12_DESCRIPTOR_HEAP_TYPE_DSV);
    _cbv_srv_uav_descriptor_size = _device->GetDescriptorHandleIncrementSize(
    D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);

    // ==================== Check 4X MSAA Quality Support ====================
    D3D12_FEATURE_DATA_MULTISAMPLE_QUALITY_LEVELS ms_quality_levels{};
    ms_quality_levels.Format = _back_buffer_format;
    ms_quality_levels.SampleCount = 4;
    ms_quality_levels.Flags = D3D12_MULTISAMPLE_QUALITY_LEVELS_FLAG_NONE;
    ms_quality_levels.NumQualityLevels = 0;
    ThrowIfFailedGfx(
        _device->CheckFeatureSupport(
            D3D12_FEATURE_MULTISAMPLE_QUALITY_LEVELS,
            &ms_quality_levels,
            sizeof(ms_quality_levels)
        )
    );

    _4x_msaa_quality = ms_quality_levels.NumQualityLevels;
    Logger::Log("4x MSAA quality levels: " + std::to_string(_4x_msaa_quality));
    assert(_4x_msaa_quality > 0 && "Unexpected MSAA quality level.");

    // ==================== Create Command Objects ====================
    CreateCommandObjects();
    
    // ==================== Create Swap Chain ====================
    CreateSwapChain();
    // Disable DXGI Alt+Enter (conflicts with GLFW)
    // ThrowIfFailedGfx(_factory->MakeWindowAssociation(static_cast<HWND>(const_cast<void*>(window_handle)), DXGI_MWA_NO_ALT_ENTER));
    
    // ==================== Create RTV And DSV Descriptor Heaps ====================
    CreateRtvAndDsvDescriptorHeaps();

    // ==================== Create Render Target View ====================
    CD3DX12_CPU_DESCRIPTOR_HANDLE rtv_heap_handle{_rtv_heap->GetCPUDescriptorHandleForHeapStart()};
	for (UINT i = 0; i < _swap_chain_buffer_count; i++) {
		ThrowIfFailedGfx(
            _swap_chain->GetBuffer(i, IID_PPV_ARGS(&_swap_chain_buffer[i]))
        );
		_device->CreateRenderTargetView(_swap_chain_buffer[i].Get(), nullptr, rtv_heap_handle);
		rtv_heap_handle.Offset(1, _rtv_descriptor_size);
	}

    // ==================== Create the depth/stencil buffer and view ====================
    D3D12_RESOURCE_DESC depth_stencil_desc{};
    depth_stencil_desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    depth_stencil_desc.Alignment = 0;
    depth_stencil_desc.Width = client_width;
    depth_stencil_desc.Height = client_height;
    depth_stencil_desc.DepthOrArraySize = 1;
    depth_stencil_desc.MipLevels = 1;
    depth_stencil_desc.Format = _depth_stencil_format;
    depth_stencil_desc.SampleDesc.Count = _4x_msaa_state ? 4 : 1;
    depth_stencil_desc.SampleDesc.Quality = _4x_msaa_state ? (_4x_msaa_quality - 1) : 0;
    depth_stencil_desc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
    depth_stencil_desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;

    D3D12_CLEAR_VALUE opt_clear{};
    opt_clear.Format = _depth_stencil_format;
    opt_clear.DepthStencil.Depth = 1.0f;
    opt_clear.DepthStencil.Stencil = 0;
    
    const auto heap_props = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_DEFAULT);
    ThrowIfFailedGfx(
        _device->CreateCommittedResource(
            &heap_props,
            D3D12_HEAP_FLAG_NONE,
            &depth_stencil_desc,
            D3D12_RESOURCE_STATE_COMMON,
            &opt_clear,
            IID_PPV_ARGS(&_depth_stencil_buffer)
        )
    );

    // Create descriptor to mip level 0 of entire resource using the
    // format of the resource.
    _device->CreateDepthStencilView(
        _depth_stencil_buffer.Get(),
        nullptr, 
        DepthStencilView()
    );
}

Graphics::~Graphics() {
    Logger::Log("Graphics destroyed");
}

void Graphics::ClearAndPresent(float r, float g, float b, float a) {
    // Transition the resource from its initial state to be used as a depth buffer.
    const auto barriers = 
    CD3DX12_RESOURCE_BARRIER::Transition(
        _depth_stencil_buffer.Get(),
        D3D12_RESOURCE_STATE_COMMON,
        D3D12_RESOURCE_STATE_DEPTH_WRITE
    );
    _command_list->ResourceBarrier(
        1, 
        &barriers
    );
}

void Graphics::CreateCommandObjects()
{
    const auto command_list_type{D3D12_COMMAND_LIST_TYPE_DIRECT};

    D3D12_COMMAND_QUEUE_DESC queue_desc{};
    queue_desc.Type = command_list_type;
    queue_desc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
    ThrowIfFailedGfx(
        _device->CreateCommandQueue(
            &queue_desc, IID_PPV_ARGS(&_command_queue)
        )
    );

    ThrowIfFailedGfx(
        _device->CreateCommandAllocator(
            command_list_type, IID_PPV_ARGS(&_command_list_alloc)
        )
    );

    ThrowIfFailedGfx(
        _device->CreateCommandList(
            0, 
            command_list_type, 
            _command_list_alloc.Get(), 
            nullptr, // Initial PipelineStateObject
            IID_PPV_ARGS(&_command_list)
        )
    );

    // Start off in a closed state. This is because the first time we 
    // refer to the command list we will Reset it, and it needs to be 
    // closed before calling Reset.
    _command_list->Close();
}

void Graphics::CreateSwapChain() {
    // Release the previous swapchain we will be recreating.
    _swap_chain.Reset();

    DXGI_SWAP_CHAIN_DESC sd{};
    sd.BufferDesc.Width = _client_width;
    sd.BufferDesc.Height = _client_height;
    sd.BufferDesc.RefreshRate.Numerator = 60;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.BufferDesc.Format = _back_buffer_format;
    sd.BufferDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
    sd.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
    sd.SampleDesc.Count = _4x_msaa_state ? 4 : 1;
    sd.SampleDesc.Quality = _4x_msaa_state ? (_4x_msaa_quality - 1) : 0;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.BufferCount = _swap_chain_buffer_count;
    sd.OutputWindow = static_cast<HWND>(const_cast<void*>(_window_handle));
    sd.Windowed = true;
    sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    
    // Note: Swap chain uses queue to perform flush.
    ThrowIfFailedGfx(
        _factory->CreateSwapChain(
            _command_queue.Get(),
            &sd, 
            _swap_chain.GetAddressOf()
        )
    );
}

void Graphics::CreateRtvAndDsvDescriptorHeaps() {
     D3D12_DESCRIPTOR_HEAP_DESC rtv_heap_desc;
    rtv_heap_desc.NumDescriptors = _swap_chain_buffer_count;
    rtv_heap_desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
    rtv_heap_desc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
    rtv_heap_desc.NodeMask = 0;
    ThrowIfFailedGfx(
        _device->CreateDescriptorHeap(
        &rtv_heap_desc, IID_PPV_ARGS(&_rtv_heap))
    );

    D3D12_DESCRIPTOR_HEAP_DESC dsv_heap_desc;
    dsv_heap_desc.NumDescriptors = 1;
    dsv_heap_desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_DSV;
    dsv_heap_desc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
    dsv_heap_desc.NodeMask = 0;
    ThrowIfFailedGfx(
        _device->CreateDescriptorHeap(
        &dsv_heap_desc, IID_PPV_ARGS(&_dsv_heap))
    );
}

D3D12_CPU_DESCRIPTOR_HANDLE Graphics::CurrentBackBufferView() const {
    // CD3DX12 constructor to offset to the RTV of the current back buffer.
    return CD3DX12_CPU_DESCRIPTOR_HANDLE(
        _rtv_heap->GetCPUDescriptorHandleForHeapStart(), // handle start
        _curr_back_buffer, // index to offset
        _rtv_descriptor_size // byte size of descriptor
    ); 
}

D3D12_CPU_DESCRIPTOR_HANDLE Graphics::DepthStencilView() const {
    return _dsv_heap->GetCPUDescriptorHandleForHeapStart();
}

void Graphics::LogAdapters() const
{
    UINT i = 0;
    IDXGIAdapter* adapter{nullptr};
    std::vector<IDXGIAdapter*> adapter_list{};
    while(_factory->EnumAdapters(i, &adapter) != DXGI_ERROR_NOT_FOUND) {
        LogAdapter(adapter);
        adapter_list.push_back(adapter);
        ++i;
    }

    for(size_t i = 0; i < adapter_list.size(); ++i) {
        LogAdapterOutputs(adapter_list[i]);
        ReleaseCom(adapter_list[i]);
    }
}

void Graphics::LogAdapter(IDXGIAdapter *adapter) const {
        DXGI_ADAPTER_DESC desc;
        adapter->GetDesc(&desc);

        std::wstring text = L"***Adapter: ";
        text += desc.Description;

        Logger::Log(text);
}

void Graphics::LogAdapterOutputs(IDXGIAdapter* adapter) const {
    UINT i = 0;
    IDXGIOutput* output = nullptr;
    while(adapter->EnumOutputs(i, &output) != DXGI_ERROR_NOT_FOUND) {
        DXGI_OUTPUT_DESC desc;
        output->GetDesc(&desc);
        
        std::wstring text = L"***Output: ";
        text += desc.DeviceName;
        Logger::Log(text);

        LogOutputDisplayModes(output, _back_buffer_format);

        ReleaseCom(output);

        ++i;
    }
}

void Graphics::LogOutputDisplayModes(IDXGIOutput* output, DXGI_FORMAT format) const {
    UINT count = 0;
    UINT flags = 0;

    // Call with nullptr to get list count.
    output->GetDisplayModeList(format, flags, &count, nullptr);

    std::vector<DXGI_MODE_DESC> mode_list(count);
    output->GetDisplayModeList(format, flags, &count, &mode_list[0]);

    for(auto& x : mode_list) {
        UINT n = x.RefreshRate.Numerator;
        UINT d = x.RefreshRate.Denominator;
        std::wstring text =
            L"Width = " + std::to_wstring(x.Width) + L" " +
            L"Height = " + std::to_wstring(x.Height) + L" " +
            L"Refresh = " + std::to_wstring(n) + L"/" + std::to_wstring(d);

        Logger::Log(text);
    }
}

void Graphics::LogFeatureLevelSupport() const {
    D3D_FEATURE_LEVEL feature_levels[] {
        D3D_FEATURE_LEVEL_11_0,
        D3D_FEATURE_LEVEL_10_0,
        D3D_FEATURE_LEVEL_9_3
    };

    D3D12_FEATURE_DATA_FEATURE_LEVELS feature_levels_info{};
    feature_levels_info.NumFeatureLevels = std::size(feature_levels);
    feature_levels_info.pFeatureLevelsRequested = feature_levels;
    ThrowIfFailedGfx(
        _device->CheckFeatureSupport(
            D3D12_FEATURE_FEATURE_LEVELS,
            &feature_levels_info,
            sizeof(feature_levels_info)
        )
    );

    auto FeatureLevelToString = [&]() {
        switch (feature_levels_info.MaxSupportedFeatureLevel) {
            case D3D_FEATURE_LEVEL_11_0: return "11_0";
            case D3D_FEATURE_LEVEL_10_0: return "10_0";
            case D3D_FEATURE_LEVEL_9_3: return "9_3";
            default: return "Unknown";
        }
    };

    Logger::Log("Feature Level Support: " + std::string(FeatureLevelToString()));
}
