#include <locale>
#include <codecvt>
#include <LesiEng/Utils/utils.hpp>

std::string lesi_utils::to_string(const std::wstring &ws) {
    std::wstring_convert<
        std::codecvt_utf8_utf16<wchar_t>
    > converter;

    return converter.to_bytes(ws);
}
