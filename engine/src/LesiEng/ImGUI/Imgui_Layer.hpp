#pragma once

#include <memory>
#include <LesiEng/Core/macros.hpp>
#include <LesiEng/Graphics/graphics_resource.hpp>

class ImGUILayer final : public GraphicsResource {
public:
    ImGUILayer(const std::shared_ptr<const class Window> window, const std::shared_ptr<class Graphics> graphics);
    ~ImGUILayer();

    DISABLE_COPY_AND_MOVE(ImGUILayer);

    void BeginImGuiFrame();
    void RenderImGui();

    static void ShowPerformanceWindow();

private:
    const std::shared_ptr<const class Window> _window{};
    const std::shared_ptr<class Graphics> _graphics{};

    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> _imgui_srv_heap{};
};
