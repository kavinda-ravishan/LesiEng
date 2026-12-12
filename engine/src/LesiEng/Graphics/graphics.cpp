#include <directx/d3dx12.h>
#include <vector>
#include <LesiEng/Core/logger.hpp>
#include <LesiEng/Graphics/Utils.hpp>
#include <LesiEng/Graphics/graphics.hpp>

Graphics::Graphics(const int width, const int height, void* window_handle) {
    Logger::Log("Graphics initializing");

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

    CreateDXGIFactory2(dxgi_factory_flags, IID_PPV_ARGS(&_factory));

    Microsoft::WRL::ComPtr<IDXGIAdapter1> adapter{};
    _factory->EnumAdapters1(0, &adapter);

    ThrowIfFailedGfx(
        D3D12CreateDevice(
            adapter.Get(),
            _feature_level,
            IID_PPV_ARGS(&_device)
        )
    );

    // create command queue
    Microsoft::WRL::ComPtr<ID3D12CommandQueue> command_queue{};
    D3D12_COMMAND_QUEUE_DESC queue_desc{};
    queue_desc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    queue_desc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
    ThrowIfFailedGfx(
        _device->CreateCommandQueue(
            &queue_desc, IID_PPV_ARGS(&command_queue)
        )
    );

    LogMSQualityLevels();
    LogAdapters();
    LogMaxSupportedFeatureLevel();
}

Graphics::~Graphics() {
    Logger::Log("Graphics destroyed");
}

void Graphics::LogMSQualityLevels() const {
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

    Logger::Log("Quality Levels: " + std::to_string(ms_quality_levels.NumQualityLevels));
}

void Graphics::LogAdapters() const
{
    UINT i = 0;
    IDXGIAdapter* adapter{nullptr};
    std::vector<IDXGIAdapter*> adapter_list{};
    while(_factory->EnumAdapters(i, &adapter) != DXGI_ERROR_NOT_FOUND) {
        DXGI_ADAPTER_DESC desc;
        adapter->GetDesc(&desc);

        std::wstring text = L"***Adapter: ";
        text += desc.Description;

        Logger::Log(text);

        adapter_list.push_back(adapter);
        
        ++i;
    }

    for(size_t i = 0; i < adapter_list.size(); ++i) {
        LogAdapterOutputs(adapter_list[i]);
        ReleaseCom(adapter_list[i]);
    }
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

#ifdef LOG_OUTPUT_DISPLAY_MODES
        LogOutputDisplayModes(output, _back_buffer_format);
#endif // LOG_OUTPUT_DISPLAY_MODES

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

void Graphics::LogMaxSupportedFeatureLevel() const {
    D3D_FEATURE_LEVEL feature_levels[3] {
        D3D_FEATURE_LEVEL_11_0,
        D3D_FEATURE_LEVEL_10_0,
        D3D_FEATURE_LEVEL_9_3
    };

    D3D12_FEATURE_DATA_FEATURE_LEVELS feature_levels_info{};
    feature_levels_info.NumFeatureLevels = 3;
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

    Logger::Log("Max Supported Feature Level: " + std::string(FeatureLevelToString()));
}
