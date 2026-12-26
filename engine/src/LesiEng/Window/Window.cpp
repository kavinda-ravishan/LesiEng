#include <string>
#include <format>

#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>

#include <LesiEng/Core/lesi_except.hpp>
#include <LesiEng/Core/logger.hpp>
#include <LesiEng/Window/window.hpp>

class LesiExceptGLFW final : public LesiExcept {
public:
    LesiExceptGLFW(const std::string& msg, const std::source_location location = std::source_location::current())
    : LesiExcept("[GLFW] " + msg, location)
    {
        const char* description;
        int code = glfwGetError(&description);

        const std::string err_msg = description ? std::format(": ({}): {}", code, description) : ": Unknown error";
        _msg += err_msg;
    }
};

Window::Window(const int width, const int height, const char* name) {
    Logger::Log("Window initializing");

    _window_size_state.width = width;
    _window_size_state.height = height;

    // for use DX12 as graphics API
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

    // Initialize the library
    if (!glfwInit()) {
        throw LesiExceptGLFW("Init Failed");
    }

    // disable window resize and maximize
    // glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
    // Create a windowed mode window and its OpenGL context
    _glfw_window_ptr = glfwCreateWindow(width, height, name, NULL, NULL);
    if (!_glfw_window_ptr) {
        LesiExceptGLFW except("Window Creation Failed");
        glfwTerminate();
        throw except;
    }

    // Minimum width = width/2, minimum height = height/2, no maximum limit
    glfwSetWindowSizeLimits(_glfw_window_ptr, width/2, height/2, GLFW_DONT_CARE, GLFW_DONT_CARE);

    // Make the window's context current
    glfwMakeContextCurrent(_glfw_window_ptr);

    _window_input_context.window = this;
    _window_input_context.keyboard = &_keyboard,
    _window_input_context.mouse = &_mouse;
    glfwSetWindowUserPointer(_glfw_window_ptr, &_window_input_context);

    // Register callbacks with the window
    glfwSetWindowFocusCallback(_glfw_window_ptr, Window::WindowFocusCallback);
    glfwSetFramebufferSizeCallback(_glfw_window_ptr, Window::FramebufferSizeCallback);
    glfwSetKeyCallback(_glfw_window_ptr, Window::KeyCallback);
    glfwSetCharCallback(_glfw_window_ptr, Window::CharCallback);
    glfwSetMouseButtonCallback(_glfw_window_ptr, Window::ButtonCallback);
    glfwSetCursorPosCallback(_glfw_window_ptr, Window::CursorPosCallback);
    glfwSetScrollCallback(_glfw_window_ptr, Window::ScrollCallback);
}

Window::~Window() {
    glfwDestroyWindow(_glfw_window_ptr);
    glfwTerminate();

    Logger::Log("Window destroyed");
}

const bool Window::IsFocused() const noexcept {
    return _is_focused;
}

const bool Window::IsFocusChanged() const noexcept {
    return _is_focus_changed;
}

const bool Window::IsResized() const noexcept {
    return _window_size_state.resized;
}

void Window::Reset() noexcept {
    _is_focus_changed = false;
    _window_size_state.resized = false;

    _keyboard.Reset();
    _mouse.Reset();
}

Keyboard& Window::GetKeyboard() noexcept {
    return _keyboard;
}

Mouse& Window::GetMouse() noexcept {
    return _mouse;
}

void* Window::GetWindowHandle() const noexcept {
    // Retrieve the Win32 window handle
    return static_cast<void*>(glfwGetWin32Window(_glfw_window_ptr));
}

GLFWwindow* Window::GetGLFWWindowHandle() const noexcept {
    return _glfw_window_ptr;
}

const Window::WindowSizeState& Window::GetWindowSizeState() const noexcept {
    return _window_size_state;
}

float Window::GetAspectRatio() const noexcept {
    return static_cast<float>(_window_size_state.width) / _window_size_state.height;
}

bool Window::WindowShouldClose() const noexcept {
    return glfwWindowShouldClose(_glfw_window_ptr);
}

void Window::PollEvents() const noexcept {
    glfwPollEvents();
}

void Window::OnWindowFocus(int focused) noexcept {
    _is_focused = (focused == GLFW_TRUE);
    _is_focus_changed = true;
}

void Window::OnBufferResize(int width, int height) noexcept {
    _window_size_state.width = width;
    _window_size_state.height = height;
    _window_size_state.resized = true;
}

void Window::WindowFocusCallback(GLFWwindow *window, int focused) noexcept {
    auto* const ctx = static_cast<WindowInputContext*>(glfwGetWindowUserPointer(window));
    if(ctx && ctx->window) {
        ctx->window->OnWindowFocus(focused);
    }
}

void Window::FramebufferSizeCallback(GLFWwindow *window, int width, int height) noexcept {
    // Handle minimization (width and height become 0 on Windows)
    if (width == 0 || height == 0) return;

    auto* const ctx = static_cast<WindowInputContext*>(glfwGetWindowUserPointer(window));
    if(ctx && ctx->window) {
        ctx->window->OnBufferResize(width, height);
    }
}

void Window::KeyCallback(GLFWwindow *window, int key, int scancode, int action, int mods) noexcept {
    auto* const ctx = static_cast<WindowInputContext*>(glfwGetWindowUserPointer(window));
    if(ctx && ctx->keyboard) {
        ctx->keyboard->HandleKey(static_cast<void*>(window), key, scancode, action, mods);
    }
}

void Window::CharCallback(GLFWwindow *window, unsigned int codepoint) noexcept {
        auto* const ctx = static_cast<WindowInputContext*>(glfwGetWindowUserPointer(window));
    if(ctx && ctx->keyboard) {
        ctx->keyboard->HandleChar(static_cast<void*>(window), codepoint);
    }
}

void Window::ButtonCallback(GLFWwindow* window, int button, int action, int mods) noexcept {
    auto* const ctx = static_cast<WindowInputContext*>(glfwGetWindowUserPointer(window));
    if(ctx && ctx->mouse) {
        ctx->mouse->HandleButton(static_cast<void*>(window), button, action, mods);
    }
}

void Window::CursorPosCallback(GLFWwindow* window, double xpos, double ypos) noexcept {
    auto* const ctx = static_cast<WindowInputContext*>(glfwGetWindowUserPointer(window));
    if(ctx && ctx->mouse) {
        ctx->mouse->HandleCursorPos(static_cast<void*>(window), xpos, ypos);
    }
}

void Window::ScrollCallback(GLFWwindow* window, double xoffset, double yoffset) noexcept {
    auto* const ctx = static_cast<WindowInputContext*>(glfwGetWindowUserPointer(window));
    if(ctx && ctx->mouse) {
        ctx->mouse->HandleScroll(static_cast<void*>(window), xoffset, yoffset);
    }
}
