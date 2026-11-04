#pragma once
#include <glm\glm.hpp>
#include <GL\glew.h>
#include <string>
#include "obj_loader.h"

struct Vertex
{
	glm::vec3 position; //offset 0
	glm::vec2 texCoord; //offset 12
	glm::vec3 normal;  //offset 20
	 //32 bytes per vertex
};
static_assert(sizeof(Vertex) == 32, "Vertex layout changed");



class Mesh
{
public:
	Mesh();
	~Mesh();

	void draw();
	void drawInstanced(unsigned int instanceCount);
	void init(Vertex* vertices, unsigned int numVertices, unsigned int* indices, unsigned int numIndices);
	void loadModel(const std::string& filename);
	void initModel(const IndexedModel& model);

private:

	GLuint vao; // DSA vertex Array
	GLuint vbo; //one buffer - vertex interleaved
	GLuint ebo; //index buffer

	enum
	{
		POSITION_VERTEXBUFFER,
		TEXCOORD_VB,
		NORMAL_VB,
		INDEX_VB,
		NUM_BUFFERS
	};

	GLuint vertexArrayObject;
	GLuint vertexArrayBuffers[NUM_BUFFERS]; // create our array of buffers
	unsigned int drawCount; //how much of the vertexArrayObject do we want to draw
};

