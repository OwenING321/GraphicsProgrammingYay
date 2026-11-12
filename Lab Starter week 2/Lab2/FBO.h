#pragma once
#include <SDL\SDL.h>
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <iostream>

class FBO
{

public:

	GLuint fBO; //Frame Buffer
	GLuint rBO; //Render Buffer
	GLuint cBO; //Colour Buffer
	GLuint bloomBO; //Bloom Buffer

	GLuint quadVAO;
	GLuint quadVBO;

	void GenerateFBO();
	void BindFBO();
	void UnbindFBO();
	void initQuads();
	void RenderFBO();

private:

	


};

