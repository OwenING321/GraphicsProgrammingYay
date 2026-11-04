#include "Mesh.h"
#include <vector>


void Mesh::init(Vertex* vertices, unsigned int numVertices, unsigned int* indices, unsigned int numIndices)
{
	IndexedModel model;
	

	//for (unsigned int i = 0; i < numVertices; i++)
	//{
	//	model.positions.push_back(*vertices[i].GetPos());
	//	model.texCoords.push_back(*vertices[i].GetTexCoord());
	//	//model.normals.push_back(*vertices[i].GetNormal());
	//}

	for (unsigned int i = 0; i < numIndices; i++)
		model.indices.push_back(indices[i]);

	initModel(model);
}

void Mesh::initModel(const IndexedModel& model)
{
	
	drawCount = model.indices.size();
	std::vector<Vertex> vertices(model.positions.size());

	for (unsigned int i = 0; i < vertices.size(); i++) {  //interleaving
		vertices[i].position = model.positions[i];
		vertices[i].texCoord = model.texCoords[i];
		vertices[i].normal = model.normals[i];
	}

	glCreateBuffers(1, &vbo);
	glNamedBufferStorage(vbo, vertices.size() * sizeof(Vertex), vertices.data(), 0);

	glCreateBuffers(1, &ebo);
	glNamedBufferStorage(ebo, model.indices.size() * sizeof(unsigned int), model.indices.data(), 0);
	
	glCreateVertexArrays(1, &vao);
	glVertexArrayVertexBuffer(vao, 0, vbo, 0, sizeof(Vertex)); // binding slot 0, stride 32
	glVertexArrayElementBuffer(vao, ebo);

	glEnableVertexArrayAttrib(vao, 0);
	glVertexArrayAttribFormat(vao, 0, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, position));
	glVertexArrayAttribBinding(vao, 0, 0);

	glEnableVertexArrayAttrib(vao, 1);
	glVertexArrayAttribFormat(vao, 1, 2, GL_FLOAT, GL_FALSE, offsetof(Vertex, texCoord));
	glVertexArrayAttribBinding(vao, 1, 0);

	glEnableVertexArrayAttrib(vao, 2);
	glVertexArrayAttribFormat(vao, 2, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, normal));
	glVertexArrayAttribBinding(vao, 2, 0);


}

Mesh::Mesh()
{
	drawCount = NULL;
}

void Mesh::loadModel(const std::string& filename)
{
	IndexedModel model = OBJModel(filename).ToIndexedModel();
	initModel(model);
}

Mesh::~Mesh()
{
	glDeleteVertexArrays(1, &vao);
	glDeleteBuffers(1, &vbo);


}

void Mesh::draw()
{
	glBindVertexArray(vao);
	
	glDrawElements(GL_TRIANGLES, drawCount, GL_UNSIGNED_INT, 0);
	//glDrawArrays(GL_TRIANGLES, 0, drawCount);
	
	glBindVertexArray(0);
}


void Mesh::drawInstanced(unsigned int instanceCount)
{
	glBindVertexArray(vao);
	glDrawElementsInstanced(GL_TRIANGLES, drawCount, GL_UNSIGNED_INT, 0, instanceCount);
	glBindVertexArray(0);


}
