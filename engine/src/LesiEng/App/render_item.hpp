#pragma once
#include <minwindef.h>
#include <DirectXMath.h>
#include <memory>
#include <string>
#include <LesiEng/Math/d3d_math.hpp>

namespace lesi_d3d_utils {
    struct SubmeshGeometry;
    struct MeshGeometry;
}

// Lightweight structure stores parameters to draw a shape. This will
// vary from app-to-app.
struct RenderItem final {
public:
    const lesi_d3d_utils::SubmeshGeometry& GetSubmesh() const;

public:
	// World matrix of the shape that describes the object’s local space
	// relative to the world space, which defines the position, 
	// orientation, and scale of the object in the world.
	DirectX::XMFLOAT4X4 world{lesi_d3d_math::Identity4x4()};
	
	// Index into GPU constant buffer corresponding to the ObjectCB 
	// for this render item.
	UINT obj_cb_index{};
	
	// Geometry associated with this render-item. Note that multiple
	// render-items can share the same geometry.
	std::shared_ptr<lesi_d3d_utils::MeshGeometry> geo{};
    std::string submesh_name{};
};
