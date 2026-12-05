#include "LesiExcept.hpp"

const char* LesiExcept::what() const noexcept {
    return _msg.c_str();
}
