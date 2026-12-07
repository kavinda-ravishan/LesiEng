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

    _window_input_context.keyboard = &_keyboard,
    _window_input_context.mouse = &_mouse;
    glfwSetWindowUserPointer(window, &_window_input_context);

    // Register callbacks with the window
    glfwSetKeyCallback(window, Keyboard::KeyCallback);
    glfwSetMouseButtonCallback(window, Mouse::ButtonCallback);
    glfwSetCursorPosCallback(window, Mouse::CursorPosCallback);
    glfwSetScrollCallback(window, Mouse::ScrollCallback);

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