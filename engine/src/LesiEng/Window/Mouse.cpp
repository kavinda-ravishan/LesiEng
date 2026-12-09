#include <sstream>
#include <GLFW/glfw3.h>
#include <LesiEng/Core/logger.hpp>
#include <LesiEng/Window/mouse.hpp>

void Mouse::HandleButton(void* window, int button, int action, int mods) noexcept {
    auto* glfw_window = static_cast<GLFWwindow*>(window);

    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        Logger::Log("Left mouse button clicked");
    }
}

void Mouse::HandleCursorPos(void* window, double xpos, double ypos) noexcept {
    auto* glfw_window = static_cast<GLFWwindow*>(window);

    std::stringstream ss;
    ss << "Cursor: (" << xpos << ", " << ypos << ")";
    Logger::Log(ss.str());
}

void Mouse::HandleScroll(void* window, double xoffset, double yoffset) noexcept {
    auto* glfw_window = static_cast<GLFWwindow*>(window);

    std::stringstream ss;
    ss << "Scroll offset: " << yoffset;
    Logger::Log(ss.str());
}
