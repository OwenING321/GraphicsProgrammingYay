
#pragma once
#include "Shader.h"
#include <glm/detail/type_vec.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <SDL\SDL.h>
#include <GL/glew.h>
#include <glm/glm.hpp>

struct TerrainShaderData {

	GLuint screenTexture;
	GLuint bloomTexture;

	float threshold;
	float blurRadius;
	float bloomStrength;
};

class TerrainShaderData : public Shader
{


public:


	struct UniformData
	{

		GLint thresholdLoc, blurLoc, bloomStrengthLoc;

	};

	void LinkUniforms() override;
	void GetShaderData(const TerrainShaderData& data);


private:

	UniformData uniforms;


};
