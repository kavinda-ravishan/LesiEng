#pragma once

class Keyboard final {
public:
    Keyboard() = default;
    ~Keyboard() = default;

    Keyboard(const Keyboard&) = delete;
    Keyboard(Keyboard&&) = delete;
    Keyboard& operator=(const Keyboard&) = delete;
    Keyboard& operator=(Keyboard&&) = delete;

    void _HandleKey(void* window, int key, int scancode, int action, int mods) noexcept;
};
