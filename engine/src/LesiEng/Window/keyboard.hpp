#pragma once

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
    void HandleKey(void* window, int key, int scancode, int action, int mods) noexcept;
    void HandleChar(void* window, unsigned int codepoint) noexcept;
};
