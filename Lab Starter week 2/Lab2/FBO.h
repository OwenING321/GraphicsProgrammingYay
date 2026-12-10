#pragma once
#include <SDL\SDL.h>
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <iostream>
#include "Display.h"

class FBO
{

public:

	void GenerateFBO(); //includes bloom
	void GenerateSceneFBO();
	void GenerateMSAAFBO();

	void BindFBO();
	void UnbindFBO();
	void initQuads();
	void RenderFBO();

	const GLuint GetColourTexture();
	const GLuint GetBloomTexture();
	const GLuint GetFrameBuffer();

	GLuint frameBuffer = -1; //Frame Buffer
	GLuint depthStencilRBO = -1; //Render Buffer
	GLuint colourTexture = -1; //Colour Buffer
	GLuint bloomTexture = -1; //Bloom Buffer

	GLuint colourRenderbuffer = -1;
	GLuint depthRenderBuffer = -1;

	GLuint quadVAO = -1;
	GLuint quadVBO = -1;
private:

	void CreateFrameBuffer();
	void CreateColorTexture();
	void CreateBloomTexture();
	void CreateDepthBuffer();
	void CheckComplete();
	void CreateMSAAColourBuffer();
	void CreateMSAADepthBuffer();

	Display display;

};

