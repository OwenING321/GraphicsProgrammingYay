#pragma once
#include "Shader.h"
#include <glm/detail/type_vec.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <SDL\SDL.h>
#include <GL/glew.h>
#include <glm/glm.hpp>

struct BloomShaderData {

	GLuint screenTexture;
	GLuint bloomTexture;

	float threshold;
	float blurRadius;
	float bloomStrength;
};

class BloomShader : public Shader
{

	
public:


	struct UniformData 
	{
		
		GLint thresholdLoc, blurLoc, bloomStrengthLoc;
		
	};

	void LinkUniforms() override;
	void GetShaderData(const BloomShaderData& data);
	void DispatchBloom(const BloomShaderData& data);

private:

	UniformData uniforms;


};