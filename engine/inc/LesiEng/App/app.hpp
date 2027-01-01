#pragma once
#include <memory>
#include <LesiEng/Core/macros.hpp>

namespace lesi_utils {
    class GameTimer;
}

class App final {
public:
    App(const int width, const int height, const char* name);
    ~App();

    DISABLE_COPY_AND_MOVE(App);

    void Go();

private:
    void InitScene();
    void DrawScene();

    void ProcessEvents();
    void ProcessInput();

private:
    std::shared_ptr<class Window> _window{};
    std::shared_ptr<class Graphics> _graphics{};
    std::unique_ptr<class ImGUILayer> _imgui_layer{};
    std::unique_ptr<lesi_utils::GameTimer> _timer{};
    
    // std::unique_ptr<class Scene> _scene{};

    bool _paused{false};
    bool _paused_by_window_focus{false};
    bool _imgui_show{true};
    bool _wireframe{false};

    // for notify Scene
    bool _window_size_changed{false};
    // for notify Scene
    bool _pso_state_changed{false};

    float _theta{};
    float _phi{};
    float _radius{};
};
