#include <LesiEng/Graphics/dxgi.hpp>
#include <directx/d3dx12.h>
#include <D3Dcompiler.h>
#include <fstream>
#include <format>
#include <LesiEng/Graphics/graphics_except.hpp>
#include <LesiEng/Utils/utils.hpp>
#include <LesiEng/Utils/d3d_utils.hpp>

Microsoft::WRL::ComPtr<ID3D12Resource> lesi_d3d_utils::CreateDefaultBuffer(
    ID3D12Device*                           device,
    ID3D12GraphicsCommandList*              cmd_list,
    const void*                             init_data,
    UINT64                                  byte_size,
    Microsoft::WRL::ComPtr<ID3D12Resource>& upload_buffer, 
    D3D12_RESOURCE_STATES                   final_state // default D3D12_RESOURCE_STATE_GENERIC_READ
)
{
    Microsoft::WRL::ComPtr<ID3D12Resource> default_buffer{};
    // Create the actual default buffer resource.
    auto heap_props_def = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_DEFAULT);
    auto resource_desc_def = CD3DX12_RESOURCE_DESC::Buffer(byte_size);
    ThrowIfFailedGfx(
        device->CreateCommittedResource(
            &heap_props_def,
            D3D12_HEAP_FLAG_NONE,
            &resource_desc_def,
            D3D12_RESOURCE_STATE_COMMON,
            nullptr,
            IID_PPV_ARGS(default_buffer.GetAddressOf())
        )
    );

    // In order to copy CPU memory data into our default buffer, we need
    // to create an intermediate upload heap.
    auto heap_props_upload = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_UPLOAD);
    auto resource_desc_upload = CD3DX12_RESOURCE_DESC::Buffer(byte_size);
    ThrowIfFailedGfx(
        device->CreateCommittedResource(
            &heap_props_upload,
            D3D12_HEAP_FLAG_NONE,
            &resource_desc_upload,
            D3D12_RESOURCE_STATE_GENERIC_READ,
            nullptr,
            IID_PPV_ARGS(upload_buffer.GetAddressOf())
        )
    );

    // Describe the data we want to copy into the default buffer.
    D3D12_SUBRESOURCE_DATA sub_resource_data {};
    sub_resource_data.pData = init_data;
    sub_resource_data.RowPitch = byte_size;
    sub_resource_data.SlicePitch = sub_resource_data.RowPitch;

    // Schedule to copy the data to the default buffer resource. 
    // At a high level, the helper function UpdateSubresources
    // will copy the CPU memory into the intermediate upload heap.
    // Then, using ID3D12CommandList::CopySubresourceRegion,
    // the intermediate upload heap data will be copied to mBuffer.
    auto resource_barrier_common2copy_dest = CD3DX12_RESOURCE_BARRIER::Transition(
        default_buffer.Get(), 
        D3D12_RESOURCE_STATE_COMMON, 
        D3D12_RESOURCE_STATE_COPY_DEST
    );
    cmd_list->ResourceBarrier(1, &resource_barrier_common2copy_dest);

    UpdateSubresources<1>(
        cmd_list, 
        default_buffer.Get(), 
        upload_buffer.Get(),
        0, 0, 1, &sub_resource_data
    );
    
    auto resource_barrier_copy_dest2generic_read = CD3DX12_RESOURCE_BARRIER::Transition(
        default_buffer.Get(),
        D3D12_RESOURCE_STATE_COPY_DEST, 
        final_state
    );
    cmd_list->ResourceBarrier(1, &resource_barrier_copy_dest2generic_read);
    // Note: uploadBuffer has to be kept alive after the above function 
    // calls because the command list has not been executed yet that
    // performs the actual copy.
    // The caller can Release the uploadBuffer after it knows the copy
    // has been executed.

    return default_buffer;
}

Microsoft::WRL::ComPtr<ID3DBlob> lesi_d3d_utils::CompileShader(
    const std::wstring&     filename,
    const D3D_SHADER_MACRO* defines,
    const std::string&      entrypoint,
    const std::string&      target
)
{
    UINT compile_flags = D3DCOMPILE_ENABLE_STRICTNESS;
#ifdef NDEBUG
    compile_flags |= D3DCOMPILE_OPTIMIZATION_LEVEL3;
#else
	compile_flags = D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif // NDEBUG

	Microsoft::WRL::ComPtr<ID3DBlob> byte_code{};
	Microsoft::WRL::ComPtr<ID3DBlob> errors{};
	HRESULT hr = D3DCompileFromFile(filename.c_str(), defines, D3D_COMPILE_STANDARD_FILE_INCLUDE,
		entrypoint.c_str(), target.c_str(), compile_flags, 0, &byte_code, &errors);

    ThrowIfFailedGfxErrBlob(hr, errors.Get());

	return byte_code;
}

Microsoft::WRL::ComPtr<ID3DBlob> lesi_d3d_utils::LoadCompiledShader(const std::wstring &filename) {
    std::ifstream fin(filename, std::ios::binary);

    if(!fin.is_open()) {
        throw LesiExcept(std::format("Unable to open file {}", lesi_utils::ToString(filename)));
    }

    fin.seekg(0, std::ios_base::end);
    std::ifstream::pos_type size = (int)fin.tellg();
    fin.seekg(0, std::ios_base::beg);
    
    Microsoft::WRL::ComPtr<ID3DBlob> blob{};
    ThrowIfFailedGfx(D3DCreateBlob(size, blob.GetAddressOf()));
    
    fin.read((char*)blob->GetBufferPointer(), size);
    fin.close();

    return blob;
}
