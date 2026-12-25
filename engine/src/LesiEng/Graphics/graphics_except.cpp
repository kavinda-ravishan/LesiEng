#include <comdef.h>
#include <wrl.h>
#include <dxgidebug.h>
#include <LesiEng/Graphics/dxgi.hpp>
#include <directx/d3d12.h>
#include <LesiEng/Core/logger.hpp>

#include <format>
#include <vector>
#include <LesiEng/Graphics/graphics_except.hpp>

static const std::string GetDXGIErrorMessages() {
    std::string dxgi_error{};
#ifndef NDEBUG
    Microsoft::WRL::ComPtr<IDXGIInfoQueue> dxgi_info_queue;
    if SUCCEEDED(
        DXGIGetDebugInterface1(
            0,
            IID_PPV_ARGS(dxgi_info_queue.GetAddressOf())
        )
    ) 
    {
        UINT64 num_messages = dxgi_info_queue->GetNumStoredMessages(DXGI_DEBUG_ALL);

        for (UINT64 i = 0; i < num_messages; ++i)
        {
            SIZE_T length = 0;

            dxgi_info_queue->GetMessage(
                DXGI_DEBUG_ALL,
                i,
                nullptr,
                &length);

            std::vector<char> bytes(length);

            auto* msg =
                reinterpret_cast<DXGI_INFO_QUEUE_MESSAGE*>(bytes.data());

            dxgi_info_queue->GetMessage(
                DXGI_DEBUG_ALL,
                i,
                msg,
                &length
            );

            std::string severity{};
            switch (msg->Severity) {
            case DXGI_INFO_QUEUE_MESSAGE_SEVERITY_CORRUPTION:
                severity = "Corruption";
                break;
            case DXGI_INFO_QUEUE_MESSAGE_SEVERITY_ERROR:
                severity = "Error";
                break;
            case DXGI_INFO_QUEUE_MESSAGE_SEVERITY_WARNING:
                severity = "Warning";
                break;
            case DXGI_INFO_QUEUE_MESSAGE_SEVERITY_INFO:
                severity = "Info";
                break;
            case DXGI_INFO_QUEUE_MESSAGE_SEVERITY_MESSAGE:
                severity = "Message";
                break;
            default:
                severity = "Unknown";
                break;
            }

            dxgi_error += "\n[DXGI-" + severity + "] " + std::string(msg->pDescription);
        }

        dxgi_info_queue->ClearStoredMessages(DXGI_DEBUG_ALL);
    }
#endif // !NDEBUG
    return dxgi_error;
}

LesiExceptGfx::LesiExceptGfx(const HRESULT error_code, const std::string& additional_info, const std::source_location location)
: LesiExcept("", location)
{
    const std::string dxgi_error = GetDXGIErrorMessages();
    if(!dxgi_error.empty()) _msg += std::format("[Error-DXGI] {}\n",  dxgi_error);

    _com_error err(error_code);
    _msg += std::format("[Error-HRESULT] {}\n",  err.ErrorMessage());

    if(!additional_info.empty()) _msg += additional_info;
}

void ThrowIfFailedGfx(const HRESULT hr, const std::source_location location) {
    if (FAILED(hr)) {
        throw LesiExceptGfx(hr, "", location);
    }
}

void ThrowIfFailedGfxErrBlob(const HRESULT hr, ID3DBlob* error_blob, const std::source_location location) {
	
    std::string error_msg{};
    if(error_blob != nullptr) {
        error_msg = std::format("[Error-D3DBlob] {}", (char*)error_blob->GetBufferPointer());
    }

    if (FAILED(hr)) {
        throw LesiExceptGfx(hr, error_msg, location);
    }
}
