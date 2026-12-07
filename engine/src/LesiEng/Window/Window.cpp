#include <sstream>
#include <string>

#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>

#include <LesiEng/Core/LesiExcept.hpp>
#include <LesiEng/Window/Window.hpp>
#include <LesiEng/Graphics/Graphics.hpp>

class LesiExceptGLFW final : public LesiExcept {
public:
    explicit LesiExceptGLFW(const std::string& msg, const std::source_location location = std::source_location::current())
    : LesiExcept("GLFW " + msg, location)
    {
        const char* description;
        int code = glfwGetError(&description);

        std::stringstream ss;
        if(description) {
            ss << ": (" << code << "): " << description;
        } else {
            ss << ": Unknown error";
        }

        _msg += ss.str();
    }
};

struct WindowInputContext {
    Keyboard* keyboard;
    Mouse* mouse;
};

static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) noexcept{
    auto* const ctx = static_cast<WindowInputContext*>(glfwGetWindowUserPointer(window));
    if(ctx && ctx->keyboard) {
        ctx->keyboard->_HandleKey(static_cast<void*>(window), key, scancode, action, mods);
    }
}

static void ButtonCallback(GLFWwindow* window, int button, int action, int mods) noexcept {
    auto* const ctx = static_cast<WindowInputContext*>(glfwGetWindowUserPointer(window));
    if(ctx && ctx->mouse) {
        ctx->mouse->_HandleButton(static_cast<void*>(window), button, action, mods);
    }
}

static void CursorPosCallback(GLFWwindow* window, double xpos, double ypos) noexcept {
    auto* const ctx = static_cast<WindowInputContext*>(glfwGetWindowUserPointer(window));
    if(ctx && ctx->mouse) {
        ctx->mouse->_HandleCursorPos(static_cast<void*>(window), xpos, ypos);
    }
}

static void ScrollCallback(GLFWwindow* window, double xoffset, double yoffset) noexcept {
    auto* const ctx = static_cast<WindowInputContext*>(glfwGetWindowUserPointer(window));
    if(ctx && ctx->mouse) {
        ctx->mouse->_HandleScroll(static_cast<void*>(window), xoffset, yoffset);
    }
}

Window::Window(const int width, const int height, const char* name) {
    GLFWwindow* window;

    // for use DX12 as graphics API
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

    /* Initialize the library */
    if (!glfwInit()) {
        throw LesiExceptGLFW("Init Failed");
    }

    // disable window resize and maximize
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
    /* Create a windowed mode window and its OpenGL context */
    window = glfwCreateWindow(width, height, name, NULL, NULL);
    if (!window) {
        LesiExceptGLFW except("Window Creation Failed");
        glfwTerminate();
        throw except;
    }

    // Retrieve the Win32 window handle
    _window_handle = static_cast<void*>(glfwGetWin32Window(window));

    /* Make the window's context current */
    glfwMakeContextCurrent(window);

    _window_input_context_ptr = std::make_unique<WindowInputContext>();
    _window_input_context_ptr->keyboard = &_keyboard,
    _window_input_context_ptr->mouse = &_mouse;
    glfwSetWindowUserPointer(window, _window_input_context_ptr.get());

    // Register callbacks with the window
    glfwSetKeyCallback(window, KeyCallback);
    glfwSetMouseButtonCallback(window, ButtonCallback);
    glfwSetCursorPosCallback(window, CursorPosCallback);
    glfwSetScrollCallback(window, ScrollCallback);

    Graphics gfx(width, height, static_cast<HWND>(_window_handle));

    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window)) {

        /* Poll for and process events */
        glfwPollEvents();

        gfx.ClearAndPresent(0.1f, 0.2f, 0.45f); // Deep blue background
    }

    glfwDestroyWindow(window);
    glfwTerminate();
}

Window::~Window() {}

void *Window::GetWindowHandle() const noexcept {
    return _window_handle;
}
