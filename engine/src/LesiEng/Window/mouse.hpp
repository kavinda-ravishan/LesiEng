#pragma once
#include <LesiEng/Core/macros.hpp>

class Mouse final {
    friend class Window;

public:
    Mouse() = default;
    ~Mouse() = default;

    DISABLE_COPY_AND_MOVE(Mouse);

    void Clear() noexcept;

private:
    void HandleButton(void* window, int button, int action, int mods) noexcept;
    void HandleCursorPos(void* window, double xpos, double ypos) noexcept;
    void HandleScroll(void* window, double xoffset, double yoffset) noexcept;
};
