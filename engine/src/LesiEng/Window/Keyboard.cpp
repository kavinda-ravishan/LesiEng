#include <GLFW/glfw3.h>
#include <LesiEng/ImGUI/Core/imgui_impl_glfw.h>
#include <LesiEng/Window/Keyboard.hpp>

char Keyboard::GetCharKey() const noexcept {
    return _key;
}

char Keyboard::GetCharKeyNR() const noexcept {
    return _key_nr;
}

bool Keyboard::KeyIsPressed(unsigned int keycode) const noexcept {
    return _keystates[keycode];
}

bool Keyboard::KeyIsPressedNR(unsigned int keycode) const noexcept {
    return _keystates_nr[keycode];
}

bool Keyboard::IsKeyStateChanged(unsigned int keycode) const noexcept {
    return _keystates_sc[keycode];
}

void Keyboard::Reset() noexcept {
    _key_nr = '\0';
    _keystates_nr.reset();
    _keystates_sc.reset();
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
    
    if(GLFW_PRESS == action)  {
        _keystates_sc[key] = true;
        _keystates[key] = _keystates_nr[key] = true;
    }
    else if(GLFW_RELEASE == action) {
        _keystates_sc[key] = true;
        _keystates[key] = _keystates_nr[key] = false;
    }
}

void Keyboard::HandleChar(void *window, unsigned int codepoint) noexcept {
    auto* glfw_window = static_cast<GLFWwindow*>(window);
    
    ImGui_ImplGlfw_CharCallback(glfw_window, codepoint);

    // Let imgui handle
    if (ImGui::GetIO().WantCaptureKeyboard) return;

    if(codepoint >= _s_n_keys) return;
    const auto key = static_cast<char>(codepoint);
    _key = _key_nr = key;
}
