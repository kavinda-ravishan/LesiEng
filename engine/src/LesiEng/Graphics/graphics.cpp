#include <directx/d3dx12.h>
#include <cassert>
#include <vector>
#include <LesiEng/Core/logger.hpp>
#include <LesiEng/Graphics/Utils.hpp>
#include <LesiEng/Graphics/graphics.hpp>

Graphics::Graphics(const int width, const int height, void* window_handle) {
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

    // ==================== Create Fence ====================
    _device->CreateFence(
        0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&_fence)
    );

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
    assert(_4x_msaa_quality > 0 && "Unexpected MSAA quality level.");

    // ==================== Create Command Objects ====================
    CreateCommandObjects();
}

Graphics::~Graphics() {
    Logger::Log("Graphics destroyed");
}

void Graphics::CreateCommandObjects() {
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
            case D3D_FEATURE_LEVEL_9_3: return "9_0";
            default: return "Unknown";
        }
    };

    Logger::Log("Feature Level Support: " + std::string(FeatureLevelToString()));
}
