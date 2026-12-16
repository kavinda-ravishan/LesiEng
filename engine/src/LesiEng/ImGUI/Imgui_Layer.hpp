#pragma once

#include <memory>
#include <LesiEng/Graphics/graphics_resource.hpp>

class ImGUILayer final : public GraphicsResource {
public:
    ImGUILayer(const std::shared_ptr<const class Window> window, const std::shared_ptr<class Graphics> graphics);
    ~ImGUILayer();

    ImGUILayer(const ImGUILayer&) = delete;
    ImGUILayer(ImGUILayer&&) = delete;
    ImGUILayer& operator=(const ImGUILayer&) = delete;
    ImGUILayer& operator=(ImGUILayer&&) = delete;

    void BeginImGuiFrame();
    void RenderImGui();

    static void ShowPerformanceWindow();

private:
    const std::shared_ptr<const class Window> _window{};
    const std::shared_ptr<class Graphics> _graphics{};

    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> _imgui_srv_heap{};
};
