#pragma once
#include <LesiEng/Core/macros.hpp>

class Mouse final {
    friend class Window;

public:
    Mouse() = default;
    ~Mouse() = default;

    DISABLE_COPY_AND_MOVE(Mouse);

    void Reset() noexcept;

    float GetXPos() const noexcept;
    float GetYPos() const noexcept;
    float GetDX() const noexcept;
    float GetDY() const noexcept;
    float GetScrollDY() const noexcept;
    bool IsLBPressed() const noexcept;
    bool IsRBPressed() const noexcept;

private:
    void HandleButton(void* window, int button, int action, int mods) noexcept;
    void HandleCursorPos(void* window, double xpos, double ypos) noexcept;
    void HandleScroll(void* window, double xoffset, double yoffset) noexcept;

private:
    float _x{}, _y{}, _dx{}, _dy{};
    float _scroll_dy{};
    bool _lb{false}, _rb{false};
};
