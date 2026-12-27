#pragma once
#include <wrl/client.h>
#include <directx/d3d12.h>
#include <directx/d3dx12.h>
#include <LesiEng/Core/macros.hpp>
#include <LesiEng/Graphics/graphics_except.hpp>
#include <LesiEng/Utils/d3d_utils.hpp>

namespace lesi_d3d_utils {
template<typename T>
class UploadBuffer final {
public:
    UploadBuffer(ID3D12Device* device, UINT element_count, bool is_constant_buffer) 
    : 
    _element_count(element_count), 
    _is_constant_buffer(is_constant_buffer), 
    // Constant buffer elements need to be multiples of 256 bytes.
    // This is because the hardware can only view constant data 
    // at m*256 byte offsets and of n*256 byte lengths. 
    // typedef struct D3D12_CONSTANT_BUFFER_VIEW_DESC {
    // UINT64 OffsetInBytes; // multiple of 256
    // UINT   SizeInBytes;   // multiple of 256
    // } D3D12_CONSTANT_BUFFER_VIEW_DESC;
    _element_byte_size(is_constant_buffer ? lesi_d3d_utils::CalcConstantBufferByteSize(sizeof(T)) : sizeof(T))
    {
        auto heap_props_upload = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_UPLOAD);
        auto resource_desc_upload = CD3DX12_RESOURCE_DESC::Buffer(_element_byte_size * element_count);
        
        ThrowIfFailedGfx(
            device->CreateCommittedResource(
                &heap_props_upload,
                D3D12_HEAP_FLAG_NONE,
                &resource_desc_upload,
                D3D12_RESOURCE_STATE_GENERIC_READ,
                nullptr,
                IID_PPV_ARGS(&_upload_cbuffer)
            )
        );

        _upload_cbuffer->Map(0, nullptr, reinterpret_cast<void**>(&_mapped_data));
        // We do not need to unmap until we are done with the resource.  However, we must not write to
        // the resource while it is in use by the GPU (so we must use synchronization techniques).
    }

    ~UploadBuffer() {
        if(_upload_cbuffer != nullptr) _upload_cbuffer->Unmap(0, nullptr);
        _mapped_data = nullptr;
    }

    DISABLE_COPY_AND_MOVE(UploadBuffer);

    ID3D12Resource* Resource() const noexcept {
        return _upload_cbuffer.Get();
    }

    void CopyData(int element_index, const T& data) noexcept {
        memcpy(&_mapped_data[element_index * _element_byte_size], &data, sizeof(T));
    }

    UINT GetElementByteSize() const noexcept {
        return _element_byte_size;
    }

    UINT GetElementCount() const noexcept {
        return _element_count;
    }

private:
    const UINT _element_count{};
    const bool _is_constant_buffer{};
    const UINT _element_byte_size{};
    Microsoft::WRL::ComPtr<ID3D12Resource> _upload_cbuffer{};
    BYTE* _mapped_data{};
};
} // namespace lesi_d3d_utils