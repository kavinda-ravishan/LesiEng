#pragma once
#include <memory>
#include <LesiEng/Window/Mouse.hpp>
#include <LesiEng/Window/Keyboard.hpp>

class Window final {
public:
    Window(const int width, const int height, const char* name);
    ~Window();

    Window(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(const Window&) = delete;
    Window& operator=(Window&&) = delete;

    void* GetWindowHandle() const noexcept;

private:
    void* _window_handle{nullptr}; // HWND

    std::unique_ptr<struct WindowInputContext> _window_input_context_ptr{};

    Keyboard _keyboard{};
    Mouse _mouse{};
};
