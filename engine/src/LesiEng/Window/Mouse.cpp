#include <format>
#include <GLFW/glfw3.h>
#include <LesiEng/ImGUI/Core/imgui_impl_glfw.h>
#include <LesiEng/Core/logger.hpp>
#include <LesiEng/Window/mouse.hpp>

void Mouse::Reset() noexcept {
    _dx = 0.0f;
    _dy = 0.0f;
    _scroll_dy = 0.0f;
}

float Mouse::GetXPos() const noexcept {
    return _x;
}

float Mouse::GetYPos() const noexcept {
    return _y;
}

float Mouse::GetDX() const noexcept {
    return _dx;
}

float Mouse::GetDY() const noexcept
{
    return _dy;
}

float Mouse::GetScrollDY() const noexcept {
    return _scroll_dy;
}

bool Mouse::IsLBPressed() const noexcept {
    return _lb;
}

bool Mouse::IsRBPressed() const noexcept {
    return _rb;
}

void Mouse::HandleButton(void *window, int button, int action, int mods) noexcept
{
    auto* glfw_window = static_cast<GLFWwindow*>(window);

    ImGui_ImplGlfw_MouseButtonCallback(glfw_window, button, action, mods);

    // Let imgui handle
    if (ImGui::GetIO().WantCaptureMouse) return;

    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        _lb = true;
    }

    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE) {
        _lb = false;
    }

    if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS) {
        _rb = true;
    }

    if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_RELEASE) {
        _rb = false;
    }

}

void Mouse::HandleCursorPos(void* window, double xpos, double ypos) noexcept {
    auto* glfw_window = static_cast<GLFWwindow*>(window);

    ImGui_ImplGlfw_CursorPosCallback(glfw_window, xpos, ypos);

    // Let imgui handle
    if (ImGui::GetIO().WantCaptureMouse) return;

    _dx = static_cast<float>(xpos - _x);
    _dy = static_cast<float>(ypos - _y);

    _x = static_cast<float>(xpos);
    _y = static_cast<float>(ypos);
    
    // Logger::Log(std::format("Cursor: ({}, {})", _x, _y));
}

void Mouse::HandleScroll(void* window, double xoffset, double yoffset) noexcept {
    auto* glfw_window = static_cast<GLFWwindow*>(window);
    
    ImGui_ImplGlfw_ScrollCallback(glfw_window, xoffset, yoffset);

    // Let imgui handle
    if (ImGui::GetIO().WantCaptureMouse) return;

    _scroll_dy = static_cast<float>(yoffset);

    // Logger::Log(std::format("Scroll offset: {}", yoffset));
}
