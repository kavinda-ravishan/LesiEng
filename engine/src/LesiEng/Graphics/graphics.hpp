#pragma once
#include <wrl/client.h>
#include <dxgi1_4.h>
#include <d3d12.h>

class Graphics final {
public:
    Graphics(const int width, const int height, void* window_handle);
    ~Graphics();

    Graphics(const Graphics&) = delete;
    Graphics(Graphics&&) = delete;
    Graphics& operator=(const Graphics&) = delete;
    Graphics& operator=(Graphics&&) = delete;

private:
    void LogAdapters() const;
    void LogAdapterOutputs(IDXGIAdapter* adapter) const;
    void LogOutputDisplayModes(IDXGIOutput* output, DXGI_FORMAT format) const;

private:
    const DXGI_FORMAT _back_buffer_format{DXGI_FORMAT_R8G8B8A8_UNORM};
    Microsoft::WRL::ComPtr<IDXGIFactory4> _factory{};
};
