#pragma once
#include "Shader.h"
#include <glm/detail/type_vec.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <SDL\SDL.h>
#include <GL/glew.h>
#include <glm/glm.hpp>

struct LightingShaderData {

	float ambient;
	float shininess;
	float specularStrength;

	int lightCount;
};

class DeferredLighting : public Shader
{

public:


	struct UniformData
	{

		GLint gNormalLoc;
		GLint gPositionLoc;
		GLint gAlbedoLoc;

		GLint ambientLoc;
		GLint shininessLoc;
		GLint SpecStrLoc;

		GLint lightCountLoc;
	};

	void LinkUniforms() override;
	void GetShaderData(const LightingShaderData& data);
	void DispatchBloom(const LightingShaderData& data);

private:

	UniformData uniforms;


};

