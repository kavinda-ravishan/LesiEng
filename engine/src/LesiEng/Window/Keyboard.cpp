#include <GLFW/glfw3.h>
#include <LesiEng/ImGUI/Core/imgui_impl_glfw.h>
#include <LesiEng/Core/logger.hpp>
#include <LesiEng/Window/Keyboard.hpp>

void Keyboard::HandleKey(void* window, int key, int scancode, int action, int mods) noexcept {
    auto* glfw_window = static_cast<GLFWwindow*>(window);
    
    ImGui_ImplGlfw_KeyCallback(glfw_window, key, scancode, action, mods);

    // Let imgui handle
    if (ImGui::GetIO().WantCaptureKeyboard) return;

    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(glfw_window, GLFW_TRUE);
    }
    
    if (key == GLFW_KEY_SPACE && action == GLFW_PRESS) {
        Logger::Log("Spacebar pressed");
    } else if (key == GLFW_KEY_SPACE && action == GLFW_RELEASE) {
        Logger::Log("Spacebar released");
    }
}

void Keyboard::HandleChar(void *window, unsigned int codepoint) noexcept {
    auto* glfw_window = static_cast<GLFWwindow*>(window);
    
    ImGui_ImplGlfw_CharCallback(glfw_window, codepoint);

    // Let imgui handle
    if (ImGui::GetIO().WantCaptureKeyboard) return;
}
