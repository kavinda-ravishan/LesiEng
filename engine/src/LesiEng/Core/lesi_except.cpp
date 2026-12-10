#include <LesiEng/Core/lesi_except.hpp>

LesiExcept::LesiExcept(
    const std::string& message, 
    const std::source_location location
) : 
_msg(
#ifndef NDEBUG
    "[" + std::string(location.function_name()) + "] [" + std::string(location.file_name()) + "(" + std::to_string(location.line()) + "," + std::to_string(location.column()) + ")] " + 
#endif // !NDEBUG
    message
) {}

const char* LesiExcept::what() const noexcept {
    return _msg.c_str();
}
