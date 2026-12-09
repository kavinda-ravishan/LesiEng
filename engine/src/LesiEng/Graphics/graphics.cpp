#include <d3d12.h>
#include <dxgi1_4.h>
#include <wrl/client.h>
#include <LesiEng/Core/lesi_except.hpp>
#include <LesiEng/Core/logger.hpp>
#include <LesiEng/Graphics/graphics.hpp>

Graphics::Graphics(const int width, const int height, void* window_handle) {
    Logger::Log("Graphics initialized");
}

Graphics::~Graphics() {
    Logger::Log("Graphics destroyed");
}
