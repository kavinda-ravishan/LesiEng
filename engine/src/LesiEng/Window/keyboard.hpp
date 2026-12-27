#pragma once
#include <bitset>
#include <LesiEng/Core/macros.hpp>

class Keyboard final {
    friend class Window;

public:
    Keyboard() = default;
    ~Keyboard() = default;

    DISABLE_COPY_AND_MOVE(Keyboard);

    char GetCharKey() const noexcept;
    // no repeats
    char GetCharKeyNR() const noexcept;
    bool KeyIsPressed(unsigned int keycode) const noexcept;
    // no repeats
    bool KeyIsPressedNR(unsigned int keycode) const noexcept;

    bool IsKeyStateChanged(unsigned int keycode) const noexcept;

    void Reset() noexcept;

private:
    void HandleKey(void* window, int key, int scancode, int action, int mods) noexcept;
    void HandleChar(void* window, unsigned int codepoint) noexcept;

private:
    static constexpr unsigned int _s_n_keys{ 512 };
    
    char _key{'\0'};
    char _key_nr{'\0'};
    std::bitset<_s_n_keys> _keystates{};
    std::bitset<_s_n_keys> _keystates_nr{}; // no repeats
    std::bitset<_s_n_keys> _keystates_sc{}; // state changed
};
