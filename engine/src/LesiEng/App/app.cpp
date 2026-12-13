#include <LesiEng/Window/window.hpp>
// #include <LesiEng/Graphics/graphics_test.hpp>
#include <LesiEng/Graphics/graphics.hpp>
#include <LesiEng/App/app.hpp>

App::App(const int width, const int height, const char* name) {
    _window = std::make_unique<Window>(width, height, name);
    // _graphics_test = std::make_unique<GraphicsTest>(width, height, static_cast<HWND>(_window->GetWindowHandle()));
    _graphics = std::make_unique<Graphics>(width, height, static_cast<HWND>(_window->GetWindowHandle()));
}

App::~App() {}

void App::Go() const {
    // Loop until the user closes the window
    // while (!_window->WindowShouldClose()) {

    //     // Poll for and process events
    //     _window->PollEvents();

    //     _graphics_test->ClearAndPresent(0.1f, 0.2f, 0.45f); // Deep blue background
    // }
}
