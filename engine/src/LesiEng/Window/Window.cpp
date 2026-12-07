#include <sstream>
#include <string>
#include <GLFW/glfw3.h>
#include <LesiEng\Core\LesiExcept.hpp>
#include <LesiEng\Window\Window.hpp>

class LesiExceptGLFW final : public LesiExcept {
public:
    explicit LesiExceptGLFW(const std::string& msg)
    : LesiExcept("GLFW " + msg)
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

    /* Initialize the library */
    if (!glfwInit()) {
        throw LesiExceptGLFW("Init Failed");
    }

    // disable window resize and maximize
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    /* Create a windowed mode window and its OpenGL context */
    window = glfwCreateWindow(width, height, name, NULL, NULL);
    if (!window)
    {
        LesiExceptGLFW except("Window Creation Failed");
        glfwTerminate();
        throw except;
    }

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

    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window))
    {
        /* Render here */
        glClear(GL_COLOR_BUFFER_BIT);

        /* Swap front and back buffers */
        glfwSwapBuffers(window);

        /* Poll for and process events */
        glfwPollEvents();
    }

    glfwTerminate();
}

Window::~Window() {}
