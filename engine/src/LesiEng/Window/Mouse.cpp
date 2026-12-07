#include <sstream>
#include <GLFW/glfw3.h>
#include <LesiEng\Core\Logger.hpp>
#include <LesiEng\Window\Window.hpp>
#include <LesiEng\Window\Mouse.hpp>

void Mouse::HandleButton(GLFWwindow *window, int button, int action, int mods) noexcept {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        Logger::Log("Left mouse button clicked");
    }
}

void Mouse::HandleCursorPos(GLFWwindow *window, double xpos, double ypos) noexcept {
    std::stringstream ss;
    ss << "Cursor: (" << xpos << ", " << ypos << ")";
    Logger::Log(ss.str());
}

void Mouse::HandleScroll(GLFWwindow *window, double xoffset, double yoffset) noexcept {
    std::stringstream ss;
    ss << "Scroll offset: " << yoffset;
    Logger::Log(ss.str());
}

void Mouse::ButtonCallback(GLFWwindow *window, int button, int action, int mods) noexcept {
    auto* const ctx = static_cast<Window::WindowInputContext*>(glfwGetWindowUserPointer(window));
    if(ctx && ctx->mouse) {
        ctx->mouse->HandleButton(window, button, action, mods);
    }
}

void Mouse::CursorPosCallback(GLFWwindow *window, double xpos, double ypos) noexcept {
    auto* const ctx = static_cast<Window::WindowInputContext*>(glfwGetWindowUserPointer(window));
    if(ctx && ctx->mouse) {
        ctx->mouse->HandleCursorPos(window, xpos, ypos);
    }
}

void Mouse::ScrollCallback(GLFWwindow *window, double xoffset, double yoffset) noexcept {
    auto* const ctx = static_cast<Window::WindowInputContext*>(glfwGetWindowUserPointer(window));
    if(ctx && ctx->mouse) {
        ctx->mouse->HandleScroll(window, xoffset, yoffset);
    }
}
