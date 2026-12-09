
#pragma once
#include "Shader.h"
#include <glm/detail/type_vec.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <SDL\SDL.h>
#include <GL/glew.h>
#include <glm/glm.hpp>

struct ObjectShaderData
{
	glm::mat4 model;

	float lightStrength;

};
class ObjectShader : public Shader
{
public: 

	struct UniformData
	{
	
		GLuint textureLoc;
		GLint lightStrengthLoc, modelLoc;

	};


	void LinkUniforms() override;
	void GetShaderData(const ObjectShaderData& data);



private:

	UniformData uniforms;
};



