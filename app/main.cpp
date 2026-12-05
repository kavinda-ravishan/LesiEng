#include <exception>
#include <sstream>
#include <string>
#include <iostream>
#include <GLFW/glfw3.h>

class LesiExcept : public std::exception {
public:
    explicit LesiExcept(const std::string& msg): _msg("GLFW " + msg) {}
    virtual ~LesiExcept() = default;

    const char* what() const noexcept override {
        return _msg.c_str();
    }
    
protected:
    std::string _msg{};
};

class LesiExceptGLFW final : public LesiExcept {
public:
    explicit LesiExceptGLFW(const std::string& msg)
    : LesiExcept(msg)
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

// 1. Key callback: best for single-trigger actions (e.g., jumping, closing, toggling)
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
    if (key == GLFW_KEY_SPACE && action == GLFW_PRESS) {
        std::cout << "Spacebar pressed\n";
    }
    else if (key == GLFW_KEY_SPACE && action == GLFW_RELEASE) {
        std::cout << "Spacebar released\n";
    }
}

// 2. Mouse button callback: best for clicks
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        std::cout << "Left mouse button clicked\n";
    }
}

// 3. Cursor position callback: triggers whenever the mouse moves
void cursor_pos_callback(GLFWwindow* window, double xpos, double ypos) {
    std::cout << "Cursor: (" << xpos << ", " << ypos << ")\n";
}

// 4. Scroll callback: triggers on mouse wheel movement
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    std::cout << "Scroll offset: " << yoffset << "\n";
}

class Window final {
public:
    Window() {
        GLFWwindow* window;

        /* Initialize the library */
        if (!glfwInit()) {
            throw LesiExceptGLFW("Init Failed");
        }

        /* Create a windowed mode window and its OpenGL context */
        window = glfwCreateWindow(640, 480, "Hello World", NULL, NULL);
        if (!window)
        {
            LesiExceptGLFW except("Window Creation Failed");
            glfwTerminate();
            throw except;
        }

        /* Make the window's context current */
        glfwMakeContextCurrent(window);

    // Register callbacks with the window
        glfwSetKeyCallback(window, key_callback);
        glfwSetMouseButtonCallback(window, mouse_button_callback);
        glfwSetCursorPosCallback(window, cursor_pos_callback);
        glfwSetScrollCallback(window, scroll_callback);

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

    ~Window() = default;

    Window(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(const Window&) = delete;
    Window& operator=(Window&&) = delete;
};

int main(void) {

    try {
        Window window;
    }
    catch(const LesiExcept e) {
        std::cerr << e.what() << "\n";
    }
	catch (const std::runtime_error& e) {
		std::cerr << "Runtime Exception: " << e.what() << std::endl;
		return EXIT_FAILURE;
	}
	catch (const std::invalid_argument& e) {
		std::cerr << "Invalid Argument Exception: " << e.what() << std::endl;
		return EXIT_FAILURE;
	}
	catch (const std::exception& e) {
		std::cerr << "Exception: " << e.what() << std::endl;
		return EXIT_FAILURE;
	}
	catch (...) {
		std::cerr << "Unknown exception occurred." << std::endl;
		return EXIT_FAILURE;
	}

    return 0;
}