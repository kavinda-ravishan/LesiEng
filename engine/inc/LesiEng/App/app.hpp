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

    void Go() const;

private:
    std::unique_ptr<class Window> _window{};
    // std::unique_ptr<class GraphicsTest> _graphics_test{};
    std::unique_ptr<class Graphics> _graphics{};
};
