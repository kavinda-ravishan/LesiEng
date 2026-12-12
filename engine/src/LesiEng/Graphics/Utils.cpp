#include <comdef.h>
#include <LesiEng/Graphics/Utils.hpp>

LesiExceptGfx::LesiExceptGfx(const HRESULT error_code, const std::source_location location)
: LesiExcept("[D3D] ", location)
{
    // Get the string description of the error code.
    _com_error err(error_code);
    std::string err_msg = err.ErrorMessage();
    _msg += err_msg;
}

void ThrowIfFailedGfx(const HRESULT hr, const std::source_location location) {
    if (FAILED(hr)) {
        throw LesiExceptGfx(hr, location);
    }
}
