#pragma once
#include <LesiEng/Window/mouse.hpp>
#include <LesiEng/Window/keyboard.hpp>

class Window final {
public:
    Window(const int width, const int height, const char* name);
    ~Window();

    Window(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(const Window&) = delete;
    Window& operator=(Window&&) = delete;

    void* GetWindowHandle() const noexcept;

    bool WindowShouldClose() const noexcept;
    void PollEvents() const noexcept;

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

    struct GLFWwindow* _glfw_window_ptr{};
    WindowInputContext _window_input_context{};
    Keyboard _keyboard{};
    Mouse _mouse{};
};
