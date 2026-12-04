#include <iostream>
#include <GLFW/glfw3.h>

// 1. Key callback: best for single-trigger actions (e.g., jumping, closing, toggling)
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
    if (key == GLFW_KEY_SPACE && action == GLFW_PRESS) {
        std::cout << "Spacebar pressed (Jump!)\n";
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


int main(void)
{
    GLFWwindow* window;

    /* Initialize the library */
    if (!glfwInit())
        return -1;

    /* Create a windowed mode window and its OpenGL context */
    window = glfwCreateWindow(640, 480, "Hello World", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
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
    return 0;
}