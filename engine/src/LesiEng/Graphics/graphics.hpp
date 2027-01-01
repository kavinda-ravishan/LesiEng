#pragma once
#include <wrl/client.h>
#include <LesiEng/Graphics/dxgi.hpp>
#include <directx/d3d12.h>
#include <memory>
#include <vector>
#include <LesiEng/Core/macros.hpp>
#include <LesiEng/Utils/color.hpp>

class Graphics final {
    friend class GraphicsResource;

public:
    Graphics(const int client_width, const int client_height, const std::shared_ptr<const class Window> window, const uint32_t num_frames_in_flight);
    ~Graphics();

    DISABLE_COPY_AND_MOVE(Graphics);

    void ResetCommandList(ID3D12CommandAllocator* const command_list_alloc = nullptr);
    void ExecuteCommandList();

    void BeginFrame(const lesi_utils::ColorRGBA color = lesi_colors::LightSteelBlue);
    void EndFrame();
	void WaitForGpu();
    
    // Uses Graphics' command allocator to record and execute resize commands.
    // Waits for all previously submitted GPU commands to complete before resizing.
    // Blocks until all resize commands have finished executing on the GPU.
    void OnResize(const int client_width, const int client_height);

    bool Get4xMsaaState() const noexcept;
    void Set4xMsaaState(const bool value);

private:
    void CreateCommandObjects();
    void CreateSwapChain(const int client_width, const int client_height);
    void CreateRtvAndDsvDescriptorHeaps();

    void PutFence(const UINT64 fence);
    void WaitForFence(const UINT64 fence);

    ID3D12Resource* CurrentBackBuffer() const;
    D3D12_CPU_DESCRIPTOR_HANDLE CurrentBackBufferView() const;
    D3D12_CPU_DESCRIPTOR_HANDLE DepthStencilView() const;
    
    void LogAdapters() const;
    void LogAdapter(IDXGIAdapter* adapter) const;
    void LogAdapterOutputs(IDXGIAdapter* adapter) const;
    void LogOutputDisplayModes(IDXGIOutput* output, DXGI_FORMAT format) const;
    void LogFeatureLevelSupport() const;

private:
    const std::shared_ptr<const class Window> _window{};
    int _client_width{};
    int _client_height{};

    const D3D_FEATURE_LEVEL _feature_level{D3D_FEATURE_LEVEL_11_0};
    const DXGI_FORMAT _back_buffer_format{DXGI_FORMAT_R8G8B8A8_UNORM};
    const DXGI_FORMAT _depth_stencil_format{DXGI_FORMAT_D24_UNORM_S8_UINT};

    Microsoft::WRL::ComPtr<IDXGIFactory6> _factory{};
    Microsoft::WRL::ComPtr<ID3D12Device> _device{};
    Microsoft::WRL::ComPtr<IDXGISwapChain> _swap_chain{};

    static constexpr int _swap_chain_buffer_count{2};
    int _curr_back_buffer{0};
    Microsoft::WRL::ComPtr<ID3D12Resource> _swap_chain_buffer[_swap_chain_buffer_count]{};
    Microsoft::WRL::ComPtr<ID3D12Resource> _depth_stencil_buffer{};
    
    D3D12_VIEWPORT _screen_viewport{};
    D3D12_RECT _scissor_rect{};

    Microsoft::WRL::ComPtr<ID3D12Fence> _fence{};
    UINT64 _current_fence{0};

    bool _4x_msaa_state{false}; // 4X MSAA enabled
    UINT _4x_msaa_quality{0}; // quality level of 4X MSAA

    Microsoft::WRL::ComPtr<ID3D12CommandQueue> _command_queue{};
    Microsoft::WRL::ComPtr<ID3D12CommandAllocator> _command_list_alloc{};
    Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> _command_list{};

    std::vector<std::unique_ptr<struct GraphicsFrameResource>> _frame_resources{};
    struct GraphicsFrameResource* _curr_frame_resource{};
    UINT _curr_frame_resource_index{0};

    UINT _rtv_descriptor_size{0};
	UINT _dsv_descriptor_size{0};
	UINT _cbv_srv_uav_descriptor_size{0};

    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> _rtv_heap{};
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> _dsv_heap{};
};
