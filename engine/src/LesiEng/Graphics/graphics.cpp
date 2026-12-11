#include <d3d12.h>
#include <dxgi1_4.h>
#include <wrl/client.h>
#include <LesiEng/Core/lesi_except.hpp>
#include <LesiEng/Core/logger.hpp>
#include <LesiEng/Graphics/graphics.hpp>

class LesiExceptGfx final : public LesiExcept {
public:
    LesiExceptGfx(const HRESULT hr, const std::source_location location = std::source_location::current())
    : LesiExcept("[GFX] ", location)
    {
        _msg += ("DirectX 12 call failed with hr: " + std::to_string(hr));
    }
};

static void ThrowIfFailed(const HRESULT hr, const std::source_location location = std::source_location::current()) {
    if (FAILED(hr)) {
        throw LesiExceptGfx(hr, location);
    }
}

Graphics::Graphics(const int width, const int height, void* window_handle) {
    Logger::Log("Graphics initialized");

    Microsoft::WRL::ComPtr<ID3D12Device> device{};

    Microsoft::WRL::ComPtr<IDXGIFactory4> factory{};
    CreateDXGIFactory1(IID_PPV_ARGS(&factory));

    Microsoft::WRL::ComPtr<IDXGIAdapter1> adapter{};
    factory->EnumAdapters1(0, &adapter);

    ThrowIfFailed(
        D3D12CreateDevice(
            adapter.Get(),
            D3D_FEATURE_LEVEL_11_0,
            IID_PPV_ARGS(&device)
        )
    );

    DXGI_FORMAT back_buffer_format{DXGI_FORMAT_R8G8B8A8_UNORM};

    D3D12_FEATURE_DATA_MULTISAMPLE_QUALITY_LEVELS ms_quality_levels{};
    ms_quality_levels.Format = back_buffer_format;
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
}

Graphics::~Graphics() {
    Logger::Log("Graphics destroyed");
}
