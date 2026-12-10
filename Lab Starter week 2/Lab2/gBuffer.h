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

	unsigned int gBuffer;
	unsigned int gPosition, gNormal, gAlbedoSpec, gDepth, gEmission = -1;

private:
	void GenerateGbuffer();
	void GenerateGbufferPosition();
	void GenerateGbufferNormal();
	void GenerateGbufferAlbedo();
	void GenerateGbufferDepth();
	void GenerateGbufferEmission();
	
	Display display;
	
};

