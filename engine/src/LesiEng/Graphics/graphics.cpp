#include <directx/d3dx12.h>
#include <cassert>
#include <vector>
#include <LesiEng/Core/logger.hpp>
#include <LesiEng/Window/window.hpp>
#include <LesiEng/Graphics/graphics_except.hpp>
#include <LesiEng/Graphics/graphics.hpp>

struct GraphicsFrameResource {
public:
    GraphicsFrameResource(ID3D12Device* device) {
        ThrowIfFailedGfx(
            device->CreateCommandAllocator(
                D3D12_COMMAND_LIST_TYPE_DIRECT,
                IID_PPV_ARGS(command_list_alloc.GetAddressOf())
            )
        );
    }

    ~GraphicsFrameResource() {}

    DISABLE_COPY_AND_MOVE(GraphicsFrameResource);

    // We cannot reset the allocator until the GPU is done processing the 
    // commands. So each frame needs their own allocator.
    Microsoft::WRL::ComPtr<ID3D12CommandAllocator> command_list_alloc{};

    // Fence value to mark commands up to this fence point. This lets us
    // check if these frame resources are still in use by the GPU.
    UINT64 fence{0};
};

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

Graphics::Graphics(const int client_width, const int client_height, const std::shared_ptr<const Window> window, const UINT num_frames_in_flight)
    : _window(window)
{
    Logger::Log("Graphics initializing");

    // ==================== Create Factory ====================
    UINT dxgi_factory_flags{0};

#ifndef NDEBUG
Microsoft::WRL::ComPtr<ID3D12Debug> debug_controller{};
if (SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&debug_controller)))) {
    debug_controller->EnableDebugLayer();

    dxgi_factory_flags |= DXGI_CREATE_FACTORY_DEBUG;

    Logger::Log("D3D12 debug layer enabled");

    Microsoft::WRL::ComPtr<ID3D12Debug1> debug_controller1{};
    if (FALSE && SUCCEEDED(debug_controller.As(&debug_controller1))) {
        debug_controller1->SetEnableGPUBasedValidation(TRUE);
        Logger::Log("GPU-based validation enabled");
    } else {
        Logger::Log("GPU-based validation unavailable or disabled", Logger::Level::Warn);
    }
} else {
    Logger::Log("Failed to enable D3D12 debug layer", Logger::Level::Warn);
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
    CreateSwapChain(client_width, client_height);
    // Disable DXGI Alt+Enter (conflicts with GLFW)
    // ThrowIfFailedGfx(_factory->MakeWindowAssociation(static_cast<HWND>(const_cast<void*>(window_handle)), DXGI_MWA_NO_ALT_ENTER));
    
    // ==================== Create RTV And DSV Descriptor Heaps ====================
    CreateRtvAndDsvDescriptorHeaps();

    // ==================== Rest of the initializations (and execute the init commands) ====================
    OnResize(client_width, client_height);

    // ==================== Build Frame Resources ====================
    for(size_t i=0; i<num_frames_in_flight; ++i) {
        auto frame_resource = std::make_unique<GraphicsFrameResource>(_device.Get());
        _frame_resources.push_back(std::move(frame_resource));
    }
}

Graphics::~Graphics() {
    if(_device != nullptr) WaitForGpu();

    const std::string dxgi_messages = GetDXGIInfoQueueMessages();
    if(!dxgi_messages.empty()) {
        Logger::Log(dxgi_messages, Logger::Level::Warn);
    }

    Logger::Log("Graphics destroyed");
}

void Graphics::ResetCommandList(ID3D12CommandAllocator* const command_list_alloc) {
    auto* const cmd_list_alloc = command_list_alloc ? command_list_alloc : _command_list_alloc.Get();
    
    // Reuse the memory associated with command recording.
    // We can only reset when the associated command lists have finished execution on the GPU.
	ThrowIfFailedGfx(cmd_list_alloc->Reset());

	// A command list can be reset after it has been added to the command queue via ExecuteCommandList.
    // Reusing the command list reuses memory.
    ThrowIfFailedGfx(_command_list->Reset(cmd_list_alloc, nullptr));
}

void Graphics::ExecuteCommandList() {
    // Done recording commands.
	ThrowIfFailedGfx(_command_list->Close());
 
    // Add the command list to the queue for execution.
	ID3D12CommandList* cmds_lists[] = { _command_list.Get() };
	_command_queue->ExecuteCommandLists(std::size(cmds_lists), cmds_lists);
}

void Graphics::BeginFrame(const lesi_utils::ColorRGBA color) {
    _curr_frame_resource_index = (_curr_frame_resource_index + 1) % _frame_resources.size();
    _curr_frame_resource = _frame_resources[_curr_frame_resource_index].get();
    // Has the GPU finished processing the commands of the current frame resource?
    // If not, wait until the GPU has completed commands up to this fence point.
    WaitForFence(_curr_frame_resource->fence);

    ResetCommandList(_curr_frame_resource->command_list_alloc.Get());

    // Indicate a state transition on the resource usage.
    const auto resource_barrier_p2rt = CD3DX12_RESOURCE_BARRIER::Transition(
        CurrentBackBuffer(),
		D3D12_RESOURCE_STATE_PRESENT, 
        D3D12_RESOURCE_STATE_RENDER_TARGET
    );
	_command_list->ResourceBarrier(1, &resource_barrier_p2rt);

    // Set the viewport and scissor rect.  This needs to be reset whenever the command list is reset.
    _command_list->RSSetViewports(1, &_screen_viewport);
    _command_list->RSSetScissorRects(1, &_scissor_rect);

    // Specify the buffers we are going to render to.
    const auto render_target_descriptor = CurrentBackBufferView();
    const auto depth_stencil_descriptor = DepthStencilView();
	_command_list->OMSetRenderTargets(1, &render_target_descriptor, true, &depth_stencil_descriptor);

    // Clear the back buffer and depth buffer.
	_command_list->ClearRenderTargetView(CurrentBackBufferView(), color.Data(), 0, nullptr);
	_command_list->ClearDepthStencilView(DepthStencilView(), D3D12_CLEAR_FLAG_DEPTH | D3D12_CLEAR_FLAG_STENCIL, 1.0f, 0, 0, nullptr);
}

void Graphics::EndFrame() {
    // Indicate a state transition on the resource usage.
    const auto resource_barrier_rt2p = CD3DX12_RESOURCE_BARRIER::Transition(
        CurrentBackBuffer(),
		D3D12_RESOURCE_STATE_RENDER_TARGET, 
        D3D12_RESOURCE_STATE_PRESENT
    );
	_command_list->ResourceBarrier(1, &resource_barrier_rt2p);

    ExecuteCommandList();
	
	// swap the back and front buffers
	ThrowIfFailedGfx(_swap_chain->Present(1, 0));
	_curr_back_buffer = (_curr_back_buffer + 1) % _swap_chain_buffer_count;

    // Advance the fence value to mark commands up to this fence point.
    _current_fence++;
    _curr_frame_resource->fence = _current_fence;
    PutFence(_current_fence);
}

void Graphics::OnResize(const int client_width, const int client_height) {
	assert(_device);
	assert(_swap_chain);
    assert(_command_list_alloc);

    Logger::Log("Window resized: " + std::to_string(client_width) + ", " + std::to_string(client_height));

    _client_width = client_width;
    _client_height = client_height;

    // Blocks the CPU until the GPU finishes all pending work, before changing any resources
	WaitForGpu();

    ResetCommandList();

	// Release the previous resources we will be recreating.
	for (int i = 0; i < _swap_chain_buffer_count; ++i) {
		_swap_chain_buffer[i].Reset();
    }
    _depth_stencil_buffer.Reset();
	
	// Resize the swap chain.
    ThrowIfFailedGfx(
        _swap_chain->ResizeBuffers(
            _swap_chain_buffer_count, 
            client_width, client_height, 
            _back_buffer_format, 
            DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH
        )
    );

	_curr_back_buffer = 0;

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

    // Create descriptor to mip level 0 of entire resource using the format of the resource.
    D3D12_DEPTH_STENCIL_VIEW_DESC dsv_desc{};
	dsv_desc.Flags = D3D12_DSV_FLAG_NONE;
	dsv_desc.ViewDimension = D3D12_DSV_DIMENSION_TEXTURE2D;
	dsv_desc.Format = _depth_stencil_format;
	dsv_desc.Texture2D.MipSlice = 0;
    _device->CreateDepthStencilView(
        _depth_stencil_buffer.Get(),
        &dsv_desc, 
        DepthStencilView()
    );
    
    // Transition the resource from its initial state to be used as a depth buffer.
    const auto barrier_common2depth = 
    CD3DX12_RESOURCE_BARRIER::Transition(
        _depth_stencil_buffer.Get(),
        D3D12_RESOURCE_STATE_COMMON,
        D3D12_RESOURCE_STATE_DEPTH_WRITE
    );
    _command_list->ResourceBarrier(
        1, 
        &barrier_common2depth
    );

    // ==================== Execute the Init+Resize/Resize commands ====================
    ExecuteCommandList();

	// Wait until Init+Resize/Resize is complete.
	WaitForGpu();

    // Update the viewport transform to cover the client area.
	_screen_viewport.TopLeftX = 0;
	_screen_viewport.TopLeftY = 0;
	_screen_viewport.Width    = static_cast<float>(client_width);
	_screen_viewport.Height   = static_cast<float>(client_height);
	_screen_viewport.MinDepth = 0.0f;
	_screen_viewport.MaxDepth = 1.0f;

    _scissor_rect = {0, 0, client_width, client_height};
}

bool Graphics::Get4xMsaaState() const noexcept {
    return _4x_msaa_state;
}

void Graphics::Set4xMsaaState(const bool value) {
    if(_4x_msaa_state != value) {
        _4x_msaa_state = value;

        // Recreate the swapchain and buffers with new multisample settings.
        CreateSwapChain(_client_width, _client_height);
        OnResize(_client_width, _client_height);
    }
}

void Graphics::WaitForGpu() {
    // Advance the fence value to mark commands up to this fence point.
    _current_fence++;
    PutFence(_current_fence);
	// Wait until the GPU has completed commands up to this fence point.
    WaitForFence(_current_fence);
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

void Graphics::CreateSwapChain(const int client_width, const int client_height) {
    // Release the previous swapchain we will be recreating.
    _swap_chain.Reset();

    DXGI_SWAP_CHAIN_DESC sd{};
    sd.BufferDesc.Width = client_width;
    sd.BufferDesc.Height = client_height;
    sd.BufferDesc.RefreshRate.Numerator = 0;
    sd.BufferDesc.RefreshRate.Denominator = 0;
    sd.BufferDesc.Format = _back_buffer_format;
    sd.BufferDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
    sd.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
    sd.SampleDesc.Count = _4x_msaa_state ? 4 : 1;
    sd.SampleDesc.Quality = _4x_msaa_state ? (_4x_msaa_quality - 1) : 0;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.BufferCount = _swap_chain_buffer_count;
    sd.OutputWindow = static_cast<HWND>(_window->GetWindowHandle());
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

void Graphics::PutFence(const UINT64 fence) {
    // Add an instruction to the command queue to set a new fence point.  Because we 
	// are on the GPU timeline, the new fence point won't be set until the GPU finishes
	// processing all the commands prior to this Signal().
    ThrowIfFailedGfx(
        _command_queue->Signal(_fence.Get(), fence)
    );
}

void Graphics::WaitForFence(const UINT64 fence) {
    // Wait until the GPU has completed commands up to this fence point.
    if(_fence->GetCompletedValue() < fence) {
        HANDLE event_handle = CreateEvent(
            nullptr,
            FALSE,
            FALSE,
            nullptr
        );

        if (event_handle == nullptr) {
            ThrowIfFailedGfx(HRESULT_FROM_WIN32(GetLastError()));
        }

        // Fire event when GPU hits current fence.  
        ThrowIfFailedGfx(
            _fence->SetEventOnCompletion(
                _current_fence,
                event_handle
            )
        );

        // Wait until the GPU hits current fence event is fired.
		WaitForSingleObject(event_handle, INFINITE);
        CloseHandle(event_handle);
	}
}

ID3D12Resource *Graphics::CurrentBackBuffer() const {
    return _swap_chain_buffer[_curr_back_buffer].Get();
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
