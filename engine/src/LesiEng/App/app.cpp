#include <chrono>
#include <LesiEng/Window/window.hpp>
#include <LesiEng/Graphics/graphics.hpp>
#include <LesiEng/App/app.hpp>

App::App(const int width, const int height, const char* name) {
    _window = std::make_unique<Window>(width, height, name);
    _graphics = std::make_unique<Graphics>(width, height, static_cast<HWND>(_window->GetWindowHandle()));
}

App::~App() {}

void App::Go() const {
    using clock = std::chrono::steady_clock;
    const auto start = clock::now();

    // Loop until the user closes the window
    while (!_window->WindowShouldClose()) {
        // Poll for and process events
        _window->PollEvents();

        if(_window->IsResized()) {
            _window->ResetWindowResizedState();
            const auto& window_state = _window->GetWindowState();
            _graphics->OnResize(window_state.width, window_state.height);
        }

        const float t =
            std::chrono::duration<float>(clock::now() - start).count();

        const float r = 0.5f + 0.5f * sinf(t * 1.0f);
        const float g = 0.5f + 0.5f * sinf(t * 1.0f + 2.094f); // +120°
        const float b = 0.5f + 0.5f * sinf(t * 1.0f + 4.188f); // +240°

        _graphics->BeginFrame(r, g, b);
        _graphics->Draw();
        _graphics->EndFrame();
    }
}
