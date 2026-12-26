#pragma once
#include <LesiEng/Core/macros.hpp>
#include <LesiEng/Window/mouse.hpp>
#include <LesiEng/Window/keyboard.hpp>

class Window final {
public:
    struct WindowSizeState {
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

    DISABLE_COPY_AND_MOVE(Window);

    const bool IsFocused() const noexcept;
    const bool IsFocusChanged() const noexcept;
    const bool IsResized() const noexcept;

    void Reset() noexcept;

    Keyboard& GetKeyboard() noexcept;
    Mouse& GetMouse() noexcept;
    void* GetWindowHandle() const noexcept;
    struct GLFWwindow* GetGLFWWindowHandle() const noexcept;
    const WindowSizeState& GetWindowSizeState() const noexcept;
    float GetAspectRatio() const noexcept;

    bool WindowShouldClose() const noexcept;
    void PollEvents() const noexcept;

    void OnWindowFocus(int focused) noexcept;
    void OnBufferResize(int width, int height) noexcept;

private:
    static void WindowFocusCallback(GLFWwindow* window, int focused) noexcept;
    static void FramebufferSizeCallback(struct GLFWwindow* window, int width, int height) noexcept;
    static void KeyCallback(struct GLFWwindow* window, int key, int scancode, int action, int mods) noexcept;
    static void CharCallback(struct GLFWwindow* window, unsigned int codepoint) noexcept;
    static void ButtonCallback(struct GLFWwindow* window, int button, int action, int mods) noexcept;
    static void CursorPosCallback(struct GLFWwindow* window, double xpos, double ypos) noexcept;
    static void ScrollCallback(struct GLFWwindow* window, double xoffset, double yoffset) noexcept;

private:
    struct GLFWwindow* _glfw_window_ptr{};
    WindowInputContext _window_input_context{};
    bool _is_focused{};
    bool _is_focus_changed{false};
    WindowSizeState _window_size_state{};
    Keyboard _keyboard{};
    Mouse _mouse{};
};
