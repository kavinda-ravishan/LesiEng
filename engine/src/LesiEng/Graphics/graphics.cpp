#include <vector>
#include <LesiEng/Core/logger.hpp>
#include <LesiEng/Graphics/Utils.hpp>
#include <LesiEng/Graphics/graphics.hpp>

Graphics::Graphics(const int width, const int height, void* window_handle) {
    Logger::Log("Graphics initialized");

    Microsoft::WRL::ComPtr<ID3D12Device> device{};

    CreateDXGIFactory1(IID_PPV_ARGS(&_factory));

    Microsoft::WRL::ComPtr<IDXGIAdapter1> adapter{};
    _factory->EnumAdapters1(0, &adapter);

    ThrowIfFailed(
        D3D12CreateDevice(
            adapter.Get(),
            D3D_FEATURE_LEVEL_11_0,
            IID_PPV_ARGS(&device)
        )
    );

    D3D12_FEATURE_DATA_MULTISAMPLE_QUALITY_LEVELS ms_quality_levels{};
    ms_quality_levels.Format = _back_buffer_format;
    ms_quality_levels.SampleCount = 4;
    ms_quality_levels.Flags = D3D12_MULTISAMPLE_QUALITY_LEVELS_FLAG_NONE;
    ms_quality_levels.NumQualityLevels = 0;
    ThrowIfFailed(
        device->CheckFeatureSupport(
            D3D12_FEATURE_MULTISAMPLE_QUALITY_LEVELS,
            &ms_quality_levels,
            sizeof(ms_quality_levels)
        )
    );

    Logger::Log("Quality Levels: " + std::to_string(ms_quality_levels.NumQualityLevels));

    LogAdapters();
}

Graphics::~Graphics() {
    Logger::Log("Graphics destroyed");
}

void Graphics::LogAdapters() const {
    UINT i = 0;
    IDXGIAdapter* adapter{nullptr};
    std::vector<IDXGIAdapter*> adapter_list{};
    while(_factory->EnumAdapters(i, &adapter) != DXGI_ERROR_NOT_FOUND)
    {
        DXGI_ADAPTER_DESC desc;
        adapter->GetDesc(&desc);

        std::wstring text = L"***Adapter: ";
        text += desc.Description;

        Logger::Log(text);

        adapter_list.push_back(adapter);
        
        ++i;
    }

    for(size_t i = 0; i < adapter_list.size(); ++i)
    {
        LogAdapterOutputs(adapter_list[i]);
        ReleaseCom(adapter_list[i]);
    }
}

void Graphics::LogAdapterOutputs(IDXGIAdapter* adapter) const {
    UINT i = 0;
    IDXGIOutput* output = nullptr;
    while(adapter->EnumOutputs(i, &output) != DXGI_ERROR_NOT_FOUND)
    {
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

    for(auto& x : mode_list)
    {
        UINT n = x.RefreshRate.Numerator;
        UINT d = x.RefreshRate.Denominator;
        std::wstring text =
            L"Width = " + std::to_wstring(x.Width) + L" " +
            L"Height = " + std::to_wstring(x.Height) + L" " +
            L"Refresh = " + std::to_wstring(n) + L"/" + std::to_wstring(d);

        Logger::Log(text);
    }
}
