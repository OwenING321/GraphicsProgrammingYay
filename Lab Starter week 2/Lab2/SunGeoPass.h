
#pragma once
#include "Shader.h"
#include <glm/detail/type_vec.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <SDL\SDL.h>
#include <GL/glew.h>
#include <glm/glm.hpp>

struct SunGeoPassData {

	glm::mat4 model;

	float glowIntensity;

};

class SunGeoPass : public Shader
{
public:

	struct UniformData
	{
		
		GLint sunTextureLoc;
		GLint glowIntensityLoc;
		GLint modelLoc;


	};

	void LinkUniforms() override;
	void GetShaderData(const SunGeoPassData& data);


private:

	UniformData uniforms{};

};

