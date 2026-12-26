#pragma once
#include <numbers>

namespace lesi_math {
constexpr double pi = std::numbers::pi;
constexpr float pi_f = std::numbers::pi_v<float>;
constexpr long double pi_ld = std::numbers::pi_v<long double>;

template<typename T>
inline constexpr T ToRadians(T degrees) noexcept {
    return degrees * std::numbers::pi_v<T> / T{180};
}

template<typename T>
inline constexpr T WrapAngle(T angle) noexcept {
    angle = std::fmod(angle + (T)pi, (T)2.0 * (T)pi);
    angle = (angle < 0) ? angle + (T)2.0 * (T)pi : angle;
    return angle - (T)pi;
}
} // namespace lesi_math

