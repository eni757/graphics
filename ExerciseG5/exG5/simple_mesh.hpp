#ifndef SIMPLE_MESH_HPP_45FC0618_A6E2_46D8_B4B8_5ED8AE914E1A
#define SIMPLE_MESH_HPP_45FC0618_A6E2_46D8_B4B8_5ED8AE914E1A

#include <glad/glad.h>

#include <vector>

#include <vmlib/stdtypes.hpp>


struct SimpleMeshData
{
	std::vector<Vec3f> positions;
	std::vector<Vec3f> colors;
	std::vector<Vec3f> normals;
};

SimpleMeshData concatenate( SimpleMeshData, SimpleMeshData const& );


GLuint create_vao( SimpleMeshData const& );

#endif // SIMPLE_MESH_HPP_45FC0618_A6E2_46D8_B4B8_5ED8AE914E1A
