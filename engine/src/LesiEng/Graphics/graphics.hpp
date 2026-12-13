#pragma once
#include <wrl/client.h>
#include <dxgi1_6.h>
#include <directx/d3d12.h>

class Graphics final {
public:
    Graphics(const int width, const int height, void* window_handle);
    ~Graphics();

    Graphics(const Graphics&) = delete;
    Graphics(Graphics&&) = delete;
    Graphics& operator=(const Graphics&) = delete;
    Graphics& operator=(Graphics&&) = delete;

private:
    void LogMSQualityLevels() const;
    void LogAdapters() const;
    void LogAdapter(IDXGIAdapter* adapter) const;
    void LogAdapterOutputs(IDXGIAdapter* adapter) const;
    void LogOutputDisplayModes(IDXGIOutput* output, DXGI_FORMAT format) const;
    void LogFeatureLevelSupport() const;

private:
    const D3D_FEATURE_LEVEL _feature_level{D3D_FEATURE_LEVEL_11_0};
    const DXGI_FORMAT _back_buffer_format{DXGI_FORMAT_R8G8B8A8_UNORM};
    Microsoft::WRL::ComPtr<IDXGIFactory6> _factory{};
    Microsoft::WRL::ComPtr<ID3D12Device> _device{};
};
