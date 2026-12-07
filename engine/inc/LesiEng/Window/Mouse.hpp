#pragma once

struct GLFWwindow;

class Mouse final {
    friend class Window;

public:
    Mouse() = default;
    ~Mouse() = default;

    Mouse(const Mouse&) = delete;
    Mouse(Mouse&&) = delete;
    Mouse& operator=(const Mouse&) = delete;
    Mouse& operator=(Mouse&&) = delete;

private:
    void HandleButton(GLFWwindow* window, int button, int action, int mods) noexcept;
    void HandleCursorPos(GLFWwindow* window, double xpos, double ypos) noexcept;
    void HandleScroll(GLFWwindow* window, double xoffset, double yoffset) noexcept;

    static void ButtonCallback(GLFWwindow* window, int button, int action, int mods) noexcept;
    static void CursorPosCallback(GLFWwindow* window, double xpos, double ypos) noexcept;
    static void ScrollCallback(GLFWwindow* window, double xoffset, double yoffset) noexcept;
};
