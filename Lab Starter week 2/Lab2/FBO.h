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

	GLuint frameBuffer; //Frame Buffer
	GLuint depthStencilRBO; //Render Buffer
	GLuint colourTexture; //Colour Buffer
	GLuint bloomTexture; //Bloom Buffer

	GLuint colourRenderbuffer;
	GLuint depthRenderBuffer;

	GLuint quadVAO;
	GLuint quadVBO;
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

