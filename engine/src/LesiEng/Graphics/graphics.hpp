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
    void CreateCommandObjects();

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
    Microsoft::WRL::ComPtr<ID3D12Fence> _fence{};

    UINT _rtv_descriptor_size{0};
	UINT _dsv_descriptor_size{0};
	UINT _cbv_srv_uav_descriptor_size{0};

    UINT _4x_msaa_quality{0};

    Microsoft::WRL::ComPtr<ID3D12CommandQueue> _command_queue{};
    Microsoft::WRL::ComPtr<ID3D12CommandAllocator> _command_list_alloc{};
    Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> _command_list{};
};
