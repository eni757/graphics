#include "simple_mesh.hpp"




GLuint create_vao( SimpleMeshData const& aMeshData )
{
	GLuint positionVBO = 0;
	glGenBuffers( 1, &positionVBO );
	glBindBuffer( GL_ARRAY_BUFFER, positionVBO );
	glBufferData(GL_ARRAY_BUFFER, aMeshData.positions.size() * sizeof(Vec3f), aMeshData.positions.data(), GL_STATIC_DRAW);

	//k cube colours


	GLuint textureVBO = 0;
	glGenBuffers( 1, &textureVBO );
	glBindBuffer( GL_ARRAY_BUFFER, textureVBO );
	glBufferData(GL_ARRAY_BUFFER, aMeshData.texcoords.size() * sizeof(Vec3f), aMeshData.texcoords.data(), GL_STATIC_DRAW);


	GLuint vao = 0;
	glGenVertexArrays( 1, &vao );
	glBindVertexArray( vao );

	glBindBuffer( GL_ARRAY_BUFFER, positionVBO );
	glVertexAttribPointer( 0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray( 0 );

	glBindBuffer( GL_ARRAY_BUFFER, textureVBO );
	glVertexAttribPointer( 1, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
	glEnableVertexAttribArray( 1 );

	glBindVertexArray(0);
	glBindBuffer( GL_ARRAY_BUFFER, 0 );

	glDeleteBuffers( 1, &positionVBO );
	glDeleteBuffers( 1, &textureVBO );

	

	return vao;
}

