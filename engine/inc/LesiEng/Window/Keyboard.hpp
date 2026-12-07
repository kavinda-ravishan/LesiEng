#pragma once

struct GLFWwindow;

class Keyboard final {
    friend class Window;

public:
    Keyboard() = default;
    ~Keyboard() = default;

    Keyboard(const Keyboard&) = delete;
    Keyboard(Keyboard&&) = delete;
    Keyboard& operator=(const Keyboard&) = delete;
    Keyboard& operator=(Keyboard&&) = delete;

private:
    static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) noexcept;
    void HandleKey(GLFWwindow* window, int key, int scancode, int action, int mods) noexcept;
};
