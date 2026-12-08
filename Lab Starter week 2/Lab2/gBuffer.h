#pragma once
#include <SDL\SDL.h>
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <iostream>
#include "Display.h"

class gBuffer
{

public:
	void CreateGbuffer();
	
	void BindGbuffer();
	void UnbindGbuffer();
	void initQuads();
	void RenderGbuffer();

	//const GLuint GetPosTexture();
	//const GLuint GetBloomTexture();
	//const GLuint GetFrameBuffer();

	unsigned int gBuffer;
	unsigned int gPosition, gNormal, gAlbedoSpec, gDepthRBO, gEmission;

private:

	void GenerateGbuffer();
	void GenerateGbufferPosition();
	void GenerateGbufferNormal();
	void GenerateGbufferAlbedo();
	void GenerateGbufferDepth();
	void GenerateGbufferEmission();

	Display display;
	
};

