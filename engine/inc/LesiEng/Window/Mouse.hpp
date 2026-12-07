#pragma once

class Mouse final {
public:
    Mouse() = default;
    ~Mouse() = default;

    Mouse(const Mouse&) = delete;
    Mouse(Mouse&&) = delete;
    Mouse& operator=(const Mouse&) = delete;
    Mouse& operator=(Mouse&&) = delete;

    void _HandleButton(void* window, int button, int action, int mods) noexcept;
    void _HandleCursorPos(void* window, double xpos, double ypos) noexcept;
    void _HandleScroll(void* window, double xoffset, double yoffset) noexcept;
};
