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
    GetDevice(*graphics)->CreateDescriptorHeap(&descriptor_heap_desc, IID_PPV_ARGS(&_imgui_srv_heap));

    // 2. Setup ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; // Optional

    ImGui::StyleColorsDark();

    // 3. Initialize Platform and Renderer backends
    // Pass 'true' to install GLFW callbacks (chains with your existing Window callbacks)
    ImGui_ImplGlfw_InitForOther(window->GetGLFWWindowHandle(), false);

    ImGui_ImplDX12_InitInfo init_info{};
    init_info.Device = GetDevice(*graphics);
    init_info.CommandQueue = GetCommandQueue(*graphics);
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

    const auto& command_list = GetCommandList(*_graphics);

    // The SRV heap MUST be bound to the command list before calling RenderDrawData
    ID3D12DescriptorHeap* heaps[] = { _imgui_srv_heap.Get() };
    command_list->SetDescriptorHeaps(_countof(heaps), heaps);

    ImGui_ImplDX12_RenderDrawData(ImGui::GetDrawData(), command_list);
}

void ImGUILayer::ShowPerformanceWindow() {
	static float frame_times[120] = {};
	static int offset = 0;

	ImGuiIO& io = ImGui::GetIO();

	float current_frame_time = 1000.0f / io.Framerate;

	frame_times[offset] = current_frame_time;
	offset = (offset + 1) % IM_ARRAYSIZE(frame_times);

	// Calculate averages
	float avg_frame_time = 0.0f;
	float min_frame_time = FLT_MAX;
	float max_frame_time = 0.0f;

	for (float ft : frame_times) {
		avg_frame_time += ft;
		min_frame_time = min(min_frame_time, ft);
		max_frame_time = max(max_frame_time, ft);
	}

	avg_frame_time /= IM_ARRAYSIZE(frame_times);

	float avg_fps = 1000.0f / avg_frame_time;
	float min_fps = 1000.0f / max_frame_time;
	float max_fps = 1000.0f / min_frame_time;

	ImGui::Begin("Performance Monitor");

	// FPS color
	ImVec4 fps_color;
	if (io.Framerate > 58.0f)
		fps_color = ImVec4(0.2f, 1.0f, 0.2f, 1.0f);      // Green
	else if (io.Framerate > 28.0f)
		fps_color = ImVec4(1.0f, 1.0f, 0.0f, 1.0f);      // Yellow
	else
		fps_color = ImVec4(1.0f, 0.3f, 0.3f, 1.0f);      // Red

	ImGui::TextColored(fps_color, "FPS: %.1f", io.Framerate);
	
	ImGui::TextColored(ImVec4(0.3f, 0.8f, 1.0f, 1.0f),
		"Average FPS: %.1f", avg_fps);
	
	ImGui::Spacing();

	ImGui::Text("FPS: %.1f (Min) - %.1f (Max)", min_fps, max_fps);

	ImGui::Separator();
	
	ImGui::TextColored(ImVec4(0.3f, 0.8f, 1.0f, 1.0f), 
		"Average Frame: %.2f ms", avg_frame_time);
	
	ImGui::Separator();

	// Blue graph
	ImGui::PushStyleColor(ImGuiCol_PlotLines,
		ImVec4(0.2f, 0.7f, 1.0f, 1.0f));

	char overlay[64];
	snprintf(overlay, sizeof(overlay), "Frame Time: %.2f ms", current_frame_time);

	ImGui::PushItemWidth(-1);
	ImGui::PlotLines(
		"##FTG",
		frame_times,
		IM_ARRAYSIZE(frame_times),
		offset,
		overlay,       // overlay text
		0.0f,
		40.0f,
		ImVec2(0, 100)
	);
	ImGui::PopItemWidth();
	
	ImGui::PopStyleColor();

	ImGui::End();

	ImGui::ShowDemoWindow();
}
