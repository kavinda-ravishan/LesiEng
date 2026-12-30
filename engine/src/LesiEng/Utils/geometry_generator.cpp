#include <DirectXColors.h>
#include <LesiEng/Utils/geometry_generator.hpp>

lesi_geo_gen::MeshData lesi_geo_gen::CreateBox() noexcept {
    static_assert(std::same_as<MeshData::Vertex, VertexPos>, "MeshData::Vertex must be VertexPos");

    auto mesh_data = MeshData();

    mesh_data.vertices = {
        { DirectX::XMFLOAT3(-1.0f, -1.0f, -1.0f) },
        { DirectX::XMFLOAT3(-1.0f, +1.0f, -1.0f) },
        { DirectX::XMFLOAT3(+1.0f, +1.0f, -1.0f) },
        { DirectX::XMFLOAT3(+1.0f, -1.0f, -1.0f) },
        { DirectX::XMFLOAT3(-1.0f, -1.0f, +1.0f) },
        { DirectX::XMFLOAT3(-1.0f, +1.0f, +1.0f) },
        { DirectX::XMFLOAT3(+1.0f, +1.0f, +1.0f) },
        { DirectX::XMFLOAT3(+1.0f, -1.0f, +1.0f) }
    };

    mesh_data.indices = {
        // front face
        0, 1, 2,
        0, 2, 3,
        // back face
        4, 6, 5,
        4, 7, 6,
        // left face
        4, 5, 1,
        4, 1, 0,
        // right face
        3, 2, 6,
        3, 6, 7,
        // top face
        1, 5, 6,
        1, 6, 2,
        // bottom face
        4, 0, 3,
        4, 3, 7
    };

    return mesh_data;
}
