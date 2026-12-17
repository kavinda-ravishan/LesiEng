#include <format>
#include <GLFW/glfw3.h>
#include <LesiEng/ImGUI/Core/imgui_impl_glfw.h>
#include <LesiEng/Core/logger.hpp>
#include <LesiEng/Window/mouse.hpp>

void Mouse::Reset() noexcept {}

void Mouse::HandleButton(void *window, int button, int action, int mods) noexcept
{
    auto* glfw_window = static_cast<GLFWwindow*>(window);

    ImGui_ImplGlfw_MouseButtonCallback(glfw_window, button, action, mods);

    // Let imgui handle
    if (ImGui::GetIO().WantCaptureMouse) return;

    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        double x, y;
        glfwGetCursorPos(glfw_window, &x, &y);

        Logger::Log(
            std::format("Left mouse button clicked at ({}, {})", x, y)
        );
    }
}

void Mouse::HandleCursorPos(void* window, double xpos, double ypos) noexcept {
    auto* glfw_window = static_cast<GLFWwindow*>(window);

    ImGui_ImplGlfw_CursorPosCallback(glfw_window, xpos, ypos);

    // Let imgui handle
    if (ImGui::GetIO().WantCaptureMouse) return;

    // Logger::Log(std::format("Cursor: ({}, {})", xpos, ypos));
}

void Mouse::HandleScroll(void* window, double xoffset, double yoffset) noexcept {
    auto* glfw_window = static_cast<GLFWwindow*>(window);
    
    ImGui_ImplGlfw_ScrollCallback(glfw_window, xoffset, yoffset);

    // Let imgui handle
    if (ImGui::GetIO().WantCaptureMouse) return;

    Logger::Log(std::format("Scroll offset: {}", yoffset));
}
