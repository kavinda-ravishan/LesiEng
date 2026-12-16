#include <GLFW/glfw3.h>
#include <format>
#include <LesiEng/ImGUI/Core/imgui_impl_glfw.h>
#include <LesiEng/Core/logger.hpp>
#include <LesiEng/Window/Keyboard.hpp>

char Keyboard::GetCharKey() const noexcept {
    return _key;
}

bool Keyboard::KeyIsPressed(unsigned char keycode) const noexcept {
    return _keystates[keycode];
}

void Keyboard::Clear() noexcept {
    _key = '\0';
}

void Keyboard::HandleKey(void *window, int key, int scancode, int action, int mods) noexcept
{
    auto* glfw_window = static_cast<GLFWwindow*>(window);
    
    ImGui_ImplGlfw_KeyCallback(glfw_window, key, scancode, action, mods);

    // Let imgui handle
    if (ImGui::GetIO().WantCaptureKeyboard) return;

    if (GLFW_KEY_ESCAPE == key && GLFW_PRESS == action) {
        glfwSetWindowShouldClose(glfw_window, GLFW_TRUE);
    }
    
    if(key >= _s_n_keys) return;

    if(GLFW_PRESS == action) _keystates[key] = true;
    if(GLFW_RELEASE == action) _keystates[key] = false;
}

void Keyboard::HandleChar(void *window, unsigned int codepoint) noexcept {
    auto* glfw_window = static_cast<GLFWwindow*>(window);
    
    ImGui_ImplGlfw_CharCallback(glfw_window, codepoint);

    // Let imgui handle
    if (ImGui::GetIO().WantCaptureKeyboard) return;

    if(codepoint >= _s_n_keys) return;
    _key = static_cast<char>(codepoint);
}
