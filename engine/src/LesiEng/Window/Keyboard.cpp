#include <GLFW/glfw3.h>
#include <LesiEng/Core/Logger.hpp>
#include <LesiEng/Window/Keyboard.hpp>

void Keyboard::_HandleKey(void* window, int key, int scancode, int action, int mods) noexcept {
    auto* glfw_window = static_cast<GLFWwindow*>(window);
    
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(glfw_window, GLFW_TRUE);
    }
    
    if (key == GLFW_KEY_SPACE && action == GLFW_PRESS) {
        Logger::Log("Spacebar pressed");
    } else if (key == GLFW_KEY_SPACE && action == GLFW_RELEASE) {
        Logger::Log("Spacebar released");
    }
}
