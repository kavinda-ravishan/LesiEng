#include <chrono>
#include <LesiEng/Core/logger.hpp>
#include <LesiEng/Utils/game_timer.hpp>
#include <LesiEng/Window/window.hpp>
#include <LesiEng/Graphics/graphics.hpp>
#include <LesiEng/ImGUI/Imgui_layer.hpp>
#include <LesiEng/App/app.hpp>

App::App(const int width, const int height, const char* name) {
    Logger::Log("App initializing");

    _window = std::make_shared<Window>(width, height, name);
    _graphics = std::make_shared<Graphics>(width, height, _window);
    _imgui_layer = std::make_unique<ImGUILayer>(_window, _graphics);
}

App::~App() {
    Logger::Log("App destroyed");
}

void App::Go() {
    Keyboard& keyboard = _window->GetKeyboard();
    Mouse& mouse = _window->GetMouse();

    GameTimer timer{};
    timer.Reset();

    using clock = std::chrono::steady_clock;
    const auto start = clock::now();

    // Loop until the user closes the window
    while (!_window->WindowShouldClose()) {
        timer.Tick();

        // Poll for and process events
        _window->PollEvents();

        if(_window->IsResized()) {
            _window->ResetWindowResizedState();
            const auto& window_state = _window->GetWindowState();
            _graphics->OnResize(window_state.width, window_state.height);
        }

        {
            constexpr char pause_key{' '};
            if(_ready_to_change_paused_state && keyboard.KeyIsPressed(pause_key)) {
                _paused = !_paused;
                _ready_to_change_paused_state = false;

                if(_paused) {
                    timer.Stop();
                } else {
                    timer.Start();
                }

                Logger::Log(std::format("Paused: {}", _paused));
            } else if(!keyboard.KeyIsPressed(pause_key)) {
                _ready_to_change_paused_state = true;
            }
        }

        if(!_paused) {
            const float t =
                std::chrono::duration<float>(clock::now() - start).count();

            const float r = 0.5f + 0.5f * sinf(t * 1.0f);
            const float g = 0.5f + 0.5f * sinf(t * 1.0f + 2.094f); // +120°
            const float b = 0.5f + 0.5f * sinf(t * 1.0f + 4.188f); // +240°

            _graphics->BeginFrame(r, g, b);
            _imgui_layer->BeginImGuiFrame();
            ImGUILayer::ShowPerformanceWindow();
            _graphics->Draw();
            _imgui_layer->RenderImGui();
            _graphics->EndFrame();
        } else {
            Sleep(100);
        }

        keyboard.Clear();
        mouse.Clear();
    }
}
