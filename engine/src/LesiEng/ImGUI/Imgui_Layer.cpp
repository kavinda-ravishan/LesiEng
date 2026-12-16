#include <LesiEng/ImGUI/Core/imgui.h>
#include <LesiEng/ImGUI/Core/imgui_impl_glfw.h>
#include <LesiEng/ImGUI/Core/imgui_impl_dx12.h>
#include <LesiEng/Core/logger.hpp>
#include <LesiEng/Window/window.hpp>
#include <LesiEng/Graphics/graphics.hpp>
#include <LesiEng/ImGUI/Imgui_Layer.hpp>

ImGUILayer::ImGUILayer(const std::shared_ptr<const Window> window, const std::shared_ptr<Graphics> graphics) 
    : _window(window), _graphics(graphics)
{
    Logger::Log("ImGUI Layer initializing");

    // 1. Create a shader-visible SRV descriptor heap for ImGui
    D3D12_DESCRIPTOR_HEAP_DESC descriptor_heap_desc{};
    descriptor_heap_desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
    descriptor_heap_desc.NumDescriptors = 1;
    descriptor_heap_desc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;
    graphics->GetDevice()->CreateDescriptorHeap(&descriptor_heap_desc, IID_PPV_ARGS(&_imgui_srv_heap));

    // 2. Setup ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; // Optional

    ImGui::StyleColorsDark();

    // 3. Initialize Platform and Renderer backends
    // Pass 'true' to install GLFW callbacks (chains with your existing Window callbacks)
    ImGui_ImplGlfw_InitForOther(window->GetGLFWWindowHandle(), true);

    ImGui_ImplDX12_InitInfo init_info{};
    init_info.Device = graphics->GetDevice();
    init_info.CommandQueue = graphics->GetCommandQueue();
    init_info.NumFramesInFlight = 2; // FrameCount; // Match your swap chain buffer count
    init_info.RTVFormat = DXGI_FORMAT_R8G8B8A8_UNORM; // Match your backbuffer format
    init_info.DSVFormat = DXGI_FORMAT_D24_UNORM_S8_UINT;
    init_info.SrvDescriptorHeap = _imgui_srv_heap.Get();
    init_info.LegacySingleSrvCpuDescriptor = _imgui_srv_heap->GetCPUDescriptorHandleForHeapStart();
    init_info.LegacySingleSrvGpuDescriptor = _imgui_srv_heap->GetGPUDescriptorHandleForHeapStart();

    ImGui_ImplDX12_Init(&init_info);
}

ImGUILayer::~ImGUILayer() {
    // For ensure GPU has finished executing all frames before destroying IMGUI resources
    _graphics->WaitForGpu();

    ImGui_ImplDX12_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    Logger::Log("ImGUI Layer destroyed");
}

void ImGUILayer::BeginImGuiFrame() {
    ImGui_ImplDX12_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void ImGUILayer::RenderImGui() {
    ImGui::Render();

    const auto& command_list = _graphics->GetCommandList();

    // The SRV heap MUST be bound to the command list before calling RenderDrawData
    ID3D12DescriptorHeap* heaps[] = { _imgui_srv_heap.Get() };
    command_list->SetDescriptorHeaps(_countof(heaps), heaps);

    ImGui_ImplDX12_RenderDrawData(ImGui::GetDrawData(), command_list);
}
