#include <GLFW/glfw3.h>
#include <LesiEng/Core/Logger.hpp>
#include <LesiEng/Window/Window.hpp>
#include <LesiEng/Window/Keyboard.hpp>

void Keyboard::KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) noexcept{
    auto* const ctx = static_cast<Window::WindowInputContext*>(glfwGetWindowUserPointer(window));
    if(ctx && ctx->keyboard) {
        ctx->keyboard->HandleKey(window, key, scancode, action, mods);
    }
}

void Keyboard::HandleKey(GLFWwindow* window, int key, int scancode, int action, int mods) noexcept {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
    if (key == GLFW_KEY_SPACE && action == GLFW_PRESS) {
        Logger::Log("Spacebar pressed");
    }
    else if (key == GLFW_KEY_SPACE && action == GLFW_RELEASE) {
        Logger::Log("Spacebar released");
    }
}
