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

namespace lesi_colors {

    inline constexpr lesi_utils::ColorRGBA White       {1.0f, 1.0f, 1.0f};
    inline constexpr lesi_utils::ColorRGBA Black       {0.0f, 0.0f, 0.0f};

    inline constexpr lesi_utils::ColorRGBA Red         {1.0f, 0.0f, 0.0f};
    inline constexpr lesi_utils::ColorRGBA Green       {0.0f, 1.0f, 0.0f};
    inline constexpr lesi_utils::ColorRGBA Blue        {0.0f, 0.0f, 1.0f};

    inline constexpr lesi_utils::ColorRGBA Yellow      {1.0f, 1.0f, 0.0f};
    inline constexpr lesi_utils::ColorRGBA Cyan        {0.0f, 1.0f, 1.0f};
    inline constexpr lesi_utils::ColorRGBA Magenta     {1.0f, 0.0f, 1.0f};

    inline constexpr lesi_utils::ColorRGBA Orange      {1.0f, 0.5f, 0.0f};
    inline constexpr lesi_utils::ColorRGBA Purple      {0.5f, 0.0f, 0.5f};
    inline constexpr lesi_utils::ColorRGBA Pink        {1.0f, 0.75f, 0.8f};

    inline constexpr lesi_utils::ColorRGBA Gray        {0.5f, 0.5f, 0.5f};
    inline constexpr lesi_utils::ColorRGBA LightGray   {0.75f, 0.75f, 0.75f};
    inline constexpr lesi_utils::ColorRGBA DarkGray    {0.25f, 0.25f, 0.25f};

    inline constexpr lesi_utils::ColorRGBA CornflowerBlue {0.392f, 0.584f, 0.929f};

    inline constexpr lesi_utils::ColorRGBA Transparent {0.0f, 0.0f, 0.0f, 0.0f};
    
    inline constexpr lesi_utils::ColorRGBA LightSteelBlue {0.690196097f, 0.768627524f, 0.870588303f};
} // namespace Colors
