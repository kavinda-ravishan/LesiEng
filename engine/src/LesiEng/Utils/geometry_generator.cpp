#include <DirectXColors.h>
#include <LesiEng/Utils/geometry_generator.hpp>

lesi_geo_gen::MeshData::Vertex lesi_geo_gen::MeshData::MidPoint(const Vertex &v0, const Vertex &v1) {
    using namespace DirectX;

    DirectX::XMVECTOR p0 = DirectX::XMLoadFloat3(&v0.position);
    DirectX::XMVECTOR p1 = DirectX::XMLoadFloat3(&v1.position);

    DirectX::XMVECTOR n0 = DirectX::XMLoadFloat3(&v0.normal);
    DirectX::XMVECTOR n1 = DirectX::XMLoadFloat3(&v1.normal);

    DirectX::XMVECTOR tan0 = DirectX::XMLoadFloat3(&v0.tangent_u);
    DirectX::XMVECTOR tan1 = DirectX::XMLoadFloat3(&v1.tangent_u);

    DirectX::XMVECTOR tex0 = DirectX::XMLoadFloat2(&v0.tex_c);
    DirectX::XMVECTOR tex1 = DirectX::XMLoadFloat2(&v1.tex_c);

    // Compute the midpoints of all the attributes.  Vectors need to be normalized
    // since linear interpolating can make them not unit length.  
    DirectX::XMVECTOR pos = 0.5f*(p0 + p1);
    DirectX::XMVECTOR normal = DirectX::XMVector3Normalize(0.5f*(n0 + n1));
    DirectX::XMVECTOR tangent = DirectX::XMVector3Normalize(0.5f*(tan0+tan1));
    DirectX::XMVECTOR tex = 0.5f*(tex0 + tex1);

    Vertex v;
    DirectX::XMStoreFloat3(&v.position, pos);
    DirectX::XMStoreFloat3(&v.normal, normal);
    DirectX::XMStoreFloat3(&v.tangent_u, tangent);
    DirectX::XMStoreFloat2(&v.tex_c, tex);

    return v;
}

lesi_geo_gen::MeshData lesi_geo_gen::CreateBox(float width, float height, float depth, uint32_t num_subdivisions) {
    static_assert(std::same_as<MeshData::Vertex, VertexMain>, "MeshData::Vertex must be VertexMain");
    
    using Vertex = MeshData::Vertex;

    MeshData mesh_data{};
    
    //
	// Create the vertices.
	//

	Vertex v[24];

	float w2 = 0.5f*width;
	float h2 = 0.5f*height;
	float d2 = 0.5f*depth;
    
	// Fill in the front face vertex data.
	v[0] = Vertex(-w2, -h2, -d2, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
	v[1] = Vertex(-w2, +h2, -d2, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f);
	v[2] = Vertex(+w2, +h2, -d2, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f);
	v[3] = Vertex(+w2, -h2, -d2, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f);

	// Fill in the back face vertex data.
	v[4] = Vertex(-w2, -h2, +d2, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f);
	v[5] = Vertex(+w2, -h2, +d2, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
	v[6] = Vertex(+w2, +h2, +d2, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f);
	v[7] = Vertex(-w2, +h2, +d2, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f);

	// Fill in the top face vertex data.
	v[8]  = Vertex(-w2, +h2, -d2, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
	v[9]  = Vertex(-w2, +h2, +d2, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f);
	v[10] = Vertex(+w2, +h2, +d2, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f);
	v[11] = Vertex(+w2, +h2, -d2, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f);

	// Fill in the bottom face vertex data.
	v[12] = Vertex(-w2, -h2, -d2, 0.0f, -1.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f);
	v[13] = Vertex(+w2, -h2, -d2, 0.0f, -1.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
	v[14] = Vertex(+w2, -h2, +d2, 0.0f, -1.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f);
	v[15] = Vertex(-w2, -h2, +d2, 0.0f, -1.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f);

	// Fill in the left face vertex data.
	v[16] = Vertex(-w2, -h2, +d2, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f);
	v[17] = Vertex(-w2, +h2, +d2, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f);
	v[18] = Vertex(-w2, +h2, -d2, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f);
	v[19] = Vertex(-w2, -h2, -d2, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f);

	// Fill in the right face vertex data.
	v[20] = Vertex(+w2, -h2, -d2, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f);
	v[21] = Vertex(+w2, +h2, -d2, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
	v[22] = Vertex(+w2, +h2, +d2, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f);
	v[23] = Vertex(+w2, -h2, +d2, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);

	mesh_data.vertices.assign(&v[0], &v[24]);
 
	//
	// Create the indices.
	//

	uint32_t i[36];

	// Fill in the front face index data
	i[0] = 0; i[1] = 1; i[2] = 2;
	i[3] = 0; i[4] = 2; i[5] = 3;

	// Fill in the back face index data
	i[6] = 4; i[7]  = 5; i[8]  = 6;
	i[9] = 4; i[10] = 6; i[11] = 7;

	// Fill in the top face index data
	i[12] = 8; i[13] =  9; i[14] = 10;
	i[15] = 8; i[16] = 10; i[17] = 11;

	// Fill in the bottom face index data
	i[18] = 12; i[19] = 13; i[20] = 14;
	i[21] = 12; i[22] = 14; i[23] = 15;

	// Fill in the left face index data
	i[24] = 16; i[25] = 17; i[26] = 18;
	i[27] = 16; i[28] = 18; i[29] = 19;

	// Fill in the right face index data
	i[30] = 20; i[31] = 21; i[32] = 22;
	i[33] = 20; i[34] = 22; i[35] = 23;

	mesh_data.indices.assign(&i[0], &i[36]);

    // Put a cap on the number of subdivisions.
    num_subdivisions = std::min<uint32_t>(num_subdivisions, 6u);

    for(uint32_t i = 0; i < num_subdivisions; ++i)
        Subdivide(mesh_data);

    return mesh_data;
}

lesi_geo_gen::MeshData lesi_geo_gen::CreateGrid(float width, float depth, uint32_t m, uint32_t n) {
    static_assert(std::same_as<MeshData::Vertex, VertexMain>, "MeshData::Vertex must be VertexMain");
    
    MeshData mesh_data;

	uint32_t vertex_count{m*n};
	uint32_t face_count{(m-1)*(n-1)*2};

	//
	// Create the vertices.
	//

	float half_width = 0.5f*width;
	float half_depth = 0.5f*depth;

	float dx = width / (n-1);
	float dz = depth / (m-1);

	float du = 1.0f / (n-1);
	float dv = 1.0f / (m-1);

	mesh_data.vertices.resize(vertex_count);
	for(uint32_t i = 0; i < m; ++i) {
		float z = half_depth - (i*dz);
		for(uint32_t j = 0; j < n; ++j) {
			float x = -half_width + (j*dx);

			mesh_data.vertices[i*n+j].position = DirectX::XMFLOAT3(x, 0.0f, z);
			mesh_data.vertices[i*n+j].normal   = DirectX::XMFLOAT3(0.0f, 1.0f, 0.0f);
			mesh_data.vertices[i*n+j].tangent_u = DirectX::XMFLOAT3(1.0f, 0.0f, 0.0f);

			// Stretch texture over grid.
			mesh_data.vertices[i*n+j].tex_c.x = j*du;
			mesh_data.vertices[i*n+j].tex_c.y = i*dv;
		}
	}
 
    //
	// Create the indices.
	//

	mesh_data.indices.resize(face_count*3); // 3 indices per face

	// Iterate over each quad and compute indices.
    uint32_t k{0};
	for(uint32_t i = 0; i < m-1; ++i) {
		for(uint32_t j = 0; j < n-1; ++j) {
			mesh_data.indices[k]   = i*n+j;
			mesh_data.indices[k+1] = i*n+j+1;
			mesh_data.indices[k+2] = (i+1)*n+j;

			mesh_data.indices[k+3] = (i+1)*n+j;
			mesh_data.indices[k+4] = i*n+j+1;
			mesh_data.indices[k+5] = (i+1)*n+j+1;

			k += 6; // next quad
		}
	}

    return mesh_data;
}

lesi_geo_gen::MeshData lesi_geo_gen::CreateSphere(float radius, uint32_t slice_count, uint32_t stack_count) {
    static_assert(std::same_as<MeshData::Vertex, VertexMain>, "MeshData::Vertex must be VertexMain");
    
    using Vertex = MeshData::Vertex;
    
    MeshData mesh_data{};
    //
    // Compute the vertices stating at the top pole and moving down the stacks.
    //

    // Poles: note that there will be texture coordinate distortion as there is
    // not a unique point on the texture map to assign to the pole when mapping
    // a rectangular texture onto a sphere.
    Vertex top_vertex(0.0f, +radius, 0.0f, 0.0f, +1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    Vertex bottom_vertex(0.0f, -radius, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);

    mesh_data.vertices.push_back(top_vertex);

    const float phi_step   = DirectX::XM_PI/stack_count;
    const float theta_step = DirectX::XM_2PI/slice_count;

    // Compute vertices for each stack ring (do not count the poles as rings).
    for(uint32_t i = 1; i <= stack_count-1; ++i) {
        float phi = i*phi_step;

        // Vertices of ring.
        for(uint32_t j = 0; j <= slice_count; ++j) {
            float theta = j*theta_step;

            Vertex v;

            // spherical to cartesian
            v.position.x = radius*sinf(phi)*cosf(theta);
            v.position.y = radius*cosf(phi);
            v.position.z = radius*sinf(phi)*sinf(theta);

            // Partial derivative of P with respect to theta
            v.tangent_u.x = -radius*sinf(phi)*sinf(theta);
            v.tangent_u.y = 0.0f;
            v.tangent_u.z = +radius*sinf(phi)*cosf(theta);

            DirectX::XMVECTOR T = DirectX::XMLoadFloat3(&v.tangent_u);
            DirectX::XMStoreFloat3(&v.tangent_u, DirectX::XMVector3Normalize(T));

            DirectX::XMVECTOR p = DirectX::XMLoadFloat3(&v.position);
            DirectX::XMStoreFloat3(&v.normal, DirectX::XMVector3Normalize(p));

            v.tex_c.x = theta / DirectX::XM_2PI;
            v.tex_c.y = phi / DirectX::XM_PI;

            mesh_data.vertices.push_back( v );
        }
    }

    mesh_data.vertices.push_back(bottom_vertex);

    //
    // Compute indices for top stack.  The top stack was written first to the vertex buffer
    // and connects the top pole to the first ring.
    //

    for(uint32_t i = 1; i <= slice_count; ++i)
    {
        mesh_data.indices.push_back(0);
        mesh_data.indices.push_back(i+1);
        mesh_data.indices.push_back(i);
    }

    //
    // Compute indices for inner stacks (not connected to poles).
    //

    // Offset the indices to the index of the first vertex in the first ring.
    // This is just skipping the top pole vertex.
    uint32_t base_index = 1;
    const uint32_t ring_vertex_count = slice_count + 1;
    for(uint32_t i = 0; i < stack_count-2; ++i) {
        for(uint32_t j = 0; j < slice_count; ++j) {
            mesh_data.indices.push_back(base_index + i*ring_vertex_count + j);
            mesh_data.indices.push_back(base_index + i*ring_vertex_count + j+1);
            mesh_data.indices.push_back(base_index + (i+1)*ring_vertex_count + j);

            mesh_data.indices.push_back(base_index + (i+1)*ring_vertex_count + j);
            mesh_data.indices.push_back(base_index + i*ring_vertex_count + j+1);
            mesh_data.indices.push_back(base_index + (i+1)*ring_vertex_count + j+1);
        }
    }

    //
    // Compute indices for bottom stack.  The bottom stack was written last to the vertex buffer
    // and connects the bottom pole to the bottom ring.
    //

    // South pole vertex was added last.
    uint32_t south_pole_index = mesh_data.vertices.size()-1;

    // Offset the indices to the index of the first vertex in the last ring.
    base_index = south_pole_index - ring_vertex_count;

    for(uint32_t i = 0; i < slice_count; ++i) {
        mesh_data.indices.push_back(south_pole_index);
        mesh_data.indices.push_back(base_index+i);
        mesh_data.indices.push_back(base_index+i+1);
    }

    return mesh_data;
}

void lesi_geo_gen::Subdivide(MeshData &mesh_data) {
    using Vertex = MeshData::Vertex;

    // Save a copy of the input geometry.
	MeshData input_copy = mesh_data;

	mesh_data.vertices.resize(0);
	mesh_data.indices.resize(0);

	//       v1
	//       *
	//      / \
	//     /   \
	//  m0*-----*m1
	//   / \   / \
	//  /   \ /   \
	// *-----*-----*
	// v0    m2     v2

	uint32_t num_tris = (uint32_t)input_copy.indices.size()/3;
	for(uint32_t i = 0; i < num_tris; ++i)
	{
		Vertex v0 = input_copy.vertices[ input_copy.indices[i*3+0] ];
		Vertex v1 = input_copy.vertices[ input_copy.indices[i*3+1] ];
		Vertex v2 = input_copy.vertices[ input_copy.indices[i*3+2] ];

		//
		// Generate the midpoints.
		//

        Vertex m0 = MeshData::MidPoint(v0, v1);
        Vertex m1 = MeshData::MidPoint(v1, v2);
        Vertex m2 = MeshData::MidPoint(v0, v2);

		//
		// Add new geometry.
		//

		mesh_data.vertices.push_back(v0); // 0
		mesh_data.vertices.push_back(v1); // 1
		mesh_data.vertices.push_back(v2); // 2
		mesh_data.vertices.push_back(m0); // 3
		mesh_data.vertices.push_back(m1); // 4
		mesh_data.vertices.push_back(m2); // 5
 
		mesh_data.indices.push_back(i*6+0);
		mesh_data.indices.push_back(i*6+3);
		mesh_data.indices.push_back(i*6+5);

		mesh_data.indices.push_back(i*6+3);
		mesh_data.indices.push_back(i*6+4);
		mesh_data.indices.push_back(i*6+5);
		
        mesh_data.indices.push_back(i*6+5);
		mesh_data.indices.push_back(i*6+4);
		mesh_data.indices.push_back(i*6+2);
		
        mesh_data.indices.push_back(i*6+3);
		mesh_data.indices.push_back(i*6+1);
		mesh_data.indices.push_back(i*6+4);
	}
}
