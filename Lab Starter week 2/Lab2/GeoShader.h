
#pragma once
#include "Shader.h"
#include <glm/detail/type_vec.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <SDL\SDL.h>
#include <GL/glew.h>
#include <glm/glm.hpp>

struct GeoShaderData {	
	glm::mat4 model;
};

class GeoShader : public Shader
{
public:
	struct UniformData
	{

		GLint modelLoc;
		GLuint lavaTextureLoc;

	};

	void LinkUniforms() override;
	void GetShaderData(const GeoShaderData& data);
	void DispatchBloom(const GeoShaderData& data);

private:

	UniformData uniforms;


};

