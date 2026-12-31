#pragma once
#include <wrl/client.h>
#include <directx/d3d12.h>
#include <DirectXCollision.h>
#include <unordered_map>
#include <string>

namespace lesi_d3d_utils {
Microsoft::WRL::ComPtr<ID3D12Resource> CreateDefaultBuffer(
    ID3D12Device*                           device,
    ID3D12GraphicsCommandList*              cmd_list,
    const void*                             init_data,
    UINT64                                  byte_size,
    Microsoft::WRL::ComPtr<ID3D12Resource>& upload_buffer,
    D3D12_RESOURCE_STATES                   final_state // default D3D12_RESOURCE_STATE_GENERIC_READ
);

inline UINT CalcConstantBufferByteSize(UINT byteSize) noexcept {
    // Constant buffers must be a multiple of the minimum hardware
    // allocation size (usually 256 bytes).  So round up to nearest
    // multiple of 256.  We do this by adding 255 and then masking off
    // the lower 2 bytes which store all bits < 256.
    // Example: Suppose byteSize = 300.
    // (300 + 255) & ~255
    // 555 & ~255
    // 0x022B & ~0x00ff
    // 0x022B & 0xff00
    // 0x0200
    // 512
    return (byteSize + 255) & ~255;
}

Microsoft::WRL::ComPtr<ID3DBlob> CompileShader(
    const std::wstring&     filename,
    const D3D_SHADER_MACRO* defines,
    const std::string&      entrypoint,
    const std::string&      target);

Microsoft::WRL::ComPtr<ID3DBlob> LoadCompiledShader(const std::wstring& filename);

// Defines a subrange of geometry in a MeshGeometry.  This is for when multiple
// geometries are stored in one vertex and index buffer.  It provides the offsets
// and data needed to draw a subset of geometry stores in the vertex and index buffers.
struct SubmeshGeometry final {
	UINT index_count{};
	UINT start_index_location{};
	INT base_vertex_location{};

    // Bounding box of the geometry defined by this submesh. 
	DirectX::BoundingBox bounds{};

	// Primitive topology.
	D3D12_PRIMITIVE_TOPOLOGY primitive_type{D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST};
};

struct MeshGeometry final {
	// Give it a name so we can look it up by name.
	std::string name{};

	// System memory copies. Use Blobs because the vertex/index format can be generic.
	// It is up to the client to cast appropriately.  
	Microsoft::WRL::ComPtr<ID3DBlob> vertex_buffer_cpu{};
	Microsoft::WRL::ComPtr<ID3DBlob> index_buffer_cpu{};

	Microsoft::WRL::ComPtr<ID3D12Resource> vertex_buffer_gpu{};
	Microsoft::WRL::ComPtr<ID3D12Resource> index_buffer_gpu{};

	Microsoft::WRL::ComPtr<ID3D12Resource> vertex_buffer_uploader{};
	Microsoft::WRL::ComPtr<ID3D12Resource> index_buffer_uploader{};

    // Data about the buffers.
	UINT vertex_byte_stride{};
	UINT vertex_buffer_byte_size{};
	DXGI_FORMAT index_format{};
	UINT index_buffer_byte_size{};

	// A MeshGeometry may store multiple geometries in one vertex/index buffer.
	// Use this container to define the Submesh geometries so we can draw
	// the Submeshes individually.
	std::unordered_map<std::string, SubmeshGeometry> draw_args{};

	D3D12_VERTEX_BUFFER_VIEW VertexBufferView() const noexcept {
		D3D12_VERTEX_BUFFER_VIEW vbv;
		vbv.BufferLocation = vertex_buffer_gpu->GetGPUVirtualAddress();
		vbv.StrideInBytes = vertex_byte_stride;
		vbv.SizeInBytes = vertex_buffer_byte_size;

		return vbv;
	}

	D3D12_INDEX_BUFFER_VIEW IndexBufferView() const noexcept {
		D3D12_INDEX_BUFFER_VIEW ibv;
		ibv.BufferLocation = index_buffer_gpu->GetGPUVirtualAddress();
		ibv.Format = index_format;
		ibv.SizeInBytes = index_buffer_byte_size;

		return ibv;
	}

	// We can free this memory after we finish upload to the GPU.
	void DisposeUploaders() noexcept {
		vertex_buffer_uploader.Reset();
		index_buffer_uploader.Reset();
	}
};

} // namespace lesi_d3d_utils
