#pragma once

class Mouse final {
    friend class Window;

public:
    Mouse() = default;
    ~Mouse() = default;

    Mouse(const Mouse&) = delete;
    Mouse(Mouse&&) = delete;
    Mouse& operator=(const Mouse&) = delete;
    Mouse& operator=(Mouse&&) = delete;

    void Clear() noexcept;

private:
    void HandleButton(void* window, int button, int action, int mods) noexcept;
    void HandleCursorPos(void* window, double xpos, double ypos) noexcept;
    void HandleScroll(void* window, double xoffset, double yoffset) noexcept;
};
