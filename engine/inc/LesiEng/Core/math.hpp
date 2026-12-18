#pragma once
#include <numbers>

// double
constexpr double pi = std::numbers::pi;

// float
constexpr float pi_f = std::numbers::pi_v<float>;

// long double
constexpr long double pi_ld = std::numbers::pi_v<long double>;

template<typename T>
constexpr T ToRadians(T degrees) noexcept {
    return degrees * std::numbers::pi_v<T> / T{180};
}
