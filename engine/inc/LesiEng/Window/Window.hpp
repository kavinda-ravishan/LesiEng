#pragma once
#include <LesiEng\Window\Mouse.hpp>
#include <LesiEng\Window\Keyboard.hpp>

class Window final {
    friend class Keyboard;
    friend class Mouse;
    
public:
    Window(const int width, const int height, const char* name);
    ~Window() = default;

    Window(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(const Window&) = delete;
    Window& operator=(Window&&) = delete;

private:
    struct WindowInputContext {
        Keyboard* keyboard;
        Mouse* mouse;
    };

    Keyboard _keyboard{};
    Mouse _mouse{};
    WindowInputContext _window_input_context{};
};
