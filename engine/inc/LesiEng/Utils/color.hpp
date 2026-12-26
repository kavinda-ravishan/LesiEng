#pragma once
#include <type_traits>
#include <array>

namespace lesi_utils {
template<typename T>
struct ColorRGBAT {
    static_assert(std::is_arithmetic_v<T>, "ColorRGBAT requires an arithmetic type");

public:
    constexpr ColorRGBAT() noexcept = default;
    constexpr ColorRGBAT(T r, T g, T b, T a = T{1}) noexcept
        : values{r, g, b, a} {}

    constexpr T& R() noexcept { return values[0]; }
    constexpr T& G() noexcept { return values[1]; }
    constexpr T& B() noexcept { return values[2]; }
    constexpr T& A() noexcept { return values[3]; }

    constexpr const T& R() const noexcept { return values[0]; }
    constexpr const T& G() const noexcept { return values[1]; }
    constexpr const T& B() const noexcept { return values[2]; }
    constexpr const T& A() const noexcept { return values[3]; }

    [[nodiscard]]
    constexpr const T* Data() const noexcept {
        return values.data();
    }

    [[nodiscard]]
    constexpr T* Data() noexcept {
        return values.data();
    }

public:
    std::array<T, 4> values{T{}, T{}, T{}, T{1}};
};

using ColorRGBA = ColorRGBAT<float>;
} // namespace lesi_utils
