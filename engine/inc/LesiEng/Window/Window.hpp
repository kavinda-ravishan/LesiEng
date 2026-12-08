#pragma once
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
    static void KeyCallback(struct GLFWwindow* window, int key, int scancode, int action, int mods) noexcept;
    static void ButtonCallback(struct GLFWwindow* window, int button, int action, int mods) noexcept;
    static void CursorPosCallback(struct GLFWwindow* window, double xpos, double ypos) noexcept;
    static void ScrollCallback(struct GLFWwindow* window, double xoffset, double yoffset) noexcept;

private:
    struct WindowInputContext {
        Keyboard* keyboard;
        Mouse* mouse;
    };

    void* _window_handle{nullptr}; // HWND
    WindowInputContext _window_input_context{};
    Keyboard _keyboard{};
    Mouse _mouse{};
};
