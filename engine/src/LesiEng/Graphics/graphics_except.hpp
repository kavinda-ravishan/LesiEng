#pragma once
#include <directx/d3d12.h>
#include <LesiEng/Core/lesi_except.hpp>

#ifndef ReleaseCom
#define ReleaseCom(x) { if(x){ x->Release(); x = 0; } }
#endif

std::string GetDXGIInfoQueueMessages();

class LesiExceptGfx final : public LesiExcept {
public:
    LesiExceptGfx(const HRESULT error_code, const std::string& additional_info = {}, const std::source_location location = std::source_location::current());
};

void ThrowIfFailedGfx(const HRESULT hr, const std::source_location location = std::source_location::current());
void ThrowIfFailedGfxErrBlob(const HRESULT hr, ID3DBlob* error_blob, const std::source_location location = std::source_location::current());
