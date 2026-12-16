#pragma once
#include <bitset>

class Keyboard final {
    friend class Window;

public:
    Keyboard() = default;
    ~Keyboard() = default;

    Keyboard(const Keyboard&) = delete;
    Keyboard(Keyboard&&) = delete;
    Keyboard& operator=(const Keyboard&) = delete;
    Keyboard& operator=(Keyboard&&) = delete;

    char GetCharKey() const noexcept;
    bool KeyIsPressed(unsigned char keycode) const noexcept;

    void Clear() noexcept;

private:
    void HandleKey(void* window, int key, int scancode, int action, int mods) noexcept;
    void HandleChar(void* window, unsigned int codepoint) noexcept;

private:
    static constexpr unsigned int _s_n_keys{ 256u };
    
    char _key{'\0'};
    std::bitset<_s_n_keys> _keystates{};
};
