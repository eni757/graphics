#ifndef SIMPLE_MESH_HPP_F42D0992_F778_4166_B2D5_DBE0D0C34F71
#define SIMPLE_MESH_HPP_F42D0992_F778_4166_B2D5_DBE0D0C34F71

#include <glad/glad.h>

#include <vector>

#include <vmlib/stdtypes.hpp>


struct SimpleMeshData
{
	std::vector<Vec3f> positions;
	std::vector<Vec3f> colors;
};

SimpleMeshData concatenate( SimpleMeshData, SimpleMeshData const& );


GLuint create_vao( SimpleMeshData const& );

#endif // SIMPLE_MESH_HPP_F42D0992_F778_4166_B2D5_DBE0D0C34F71
