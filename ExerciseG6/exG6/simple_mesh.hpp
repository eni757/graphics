#ifndef SIMPLE_MESH_HPP_27D8A1A5_5DCD_4BDC_84F9_46E5C9B08404
#define SIMPLE_MESH_HPP_27D8A1A5_5DCD_4BDC_84F9_46E5C9B08404

#include <glad/glad.h>

#include <vector>

#include <vmlib/stdtypes.hpp>


struct SimpleMeshData
{
	std::vector<Vec3f> positions;
	std::vector<Vec2f> texcoords;
};

// SimpleMeshData concatenate( SimpleMeshData, SimpleMeshData const& );


GLuint create_vao( SimpleMeshData const& );

#endif // SIMPLE_MESH_HPP_27D8A1A5_5DCD_4BDC_84F9_46E5C9B08404
