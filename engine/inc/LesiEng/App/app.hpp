#pragma once
#include <memory>
#include <LesiEng/Core/macros.hpp>

class App final {
public:
    App(const int width, const int height, const char* name);
    ~App();

    DISABLE_COPY_AND_MOVE(App);

    void Go();

private:
    std::shared_ptr<class Window> _window{};
    std::shared_ptr<class Graphics> _graphics{};
    std::unique_ptr<class ImGUILayer> _imgui_layer{};

    bool _paused{false};
    bool _ready_to_change_paused_state{true};
};
