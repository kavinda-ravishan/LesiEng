#pragma once
#include <LesiEng/Window/mouse.hpp>
#include <LesiEng/Window/keyboard.hpp>

class Window final {
public:
    struct WindowState {
        int width{0};
        int height{0};
        bool resized{false};
    };

private:
    struct WindowInputContext {
        Window* window{};
        Keyboard* keyboard{};
        Mouse* mouse{};
    };

public:
    Window(const int width, const int height, const char* name);
    ~Window();

    Window(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(const Window&) = delete;
    Window& operator=(Window&&) = delete;

    const bool& IsResized() const noexcept;

    Keyboard& GetKeyboard() noexcept;
    Mouse& GetMouse() noexcept;
    void* GetWindowHandle() const noexcept;
    struct GLFWwindow* GetGLFWWindowHandle() const noexcept;
    const WindowState& GetWindowState() const noexcept;

    void ResetWindowResizedState() noexcept;

    bool WindowShouldClose() const noexcept;
    void PollEvents() const noexcept;

    void OnBufferResize(int width, int height) noexcept;

private:
    static void FramebufferSizeCallback(struct GLFWwindow* window, int width, int height) noexcept;
    static void KeyCallback(struct GLFWwindow* window, int key, int scancode, int action, int mods) noexcept;
    static void CharCallback(struct GLFWwindow* window, unsigned int codepoint) noexcept;
    static void ButtonCallback(struct GLFWwindow* window, int button, int action, int mods) noexcept;
    static void CursorPosCallback(struct GLFWwindow* window, double xpos, double ypos) noexcept;
    static void ScrollCallback(struct GLFWwindow* window, double xoffset, double yoffset) noexcept;

private:
    struct GLFWwindow* _glfw_window_ptr{};
    WindowInputContext _window_input_context{};
    WindowState _window_state{};
    Keyboard _keyboard{};
    Mouse _mouse{};
};
