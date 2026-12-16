#pragma once
#include <memory>

class App final {
public:
    App(const int width, const int height, const char* name);
    ~App();

    App(const App&) = delete;
    App(App&&) = delete;
    App& operator=(const App&) = delete;
    App& operator=(App&&) = delete;

    void Go();

private:
    std::shared_ptr<class Window> _window{};
    std::shared_ptr<class Graphics> _graphics{};
    std::unique_ptr<class ImGUILayer> _imgui_layer{};

    bool _paused{false};
    bool _ready_to_change_paused_state{true};
};
