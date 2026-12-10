
#pragma once
#include "Shader.h"
#include <glm/detail/type_vec.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <SDL\SDL.h>
#include <GL/glew.h>
#include <glm/glm.hpp>

struct PlanetGeoPassData {

	glm::mat4 model;

	float maxDist;
	float minDist;
	float time;
	glm::vec3 fogColor;
	glm::vec3 camPos;
	
};

class PlanetGeoPass : public Shader
{
public:

	struct UniformData
	{
		GLint modelLoc;
		GLuint lavaTextureLoc;
		GLuint noiseTextureLoc;
		
		GLint camPosLoc;

		GLint fogColorLoc;
		GLint maxDistLoc;
		GLint minDistLoc;

		GLint timeLoc;

	
	};

	void LinkUniforms() override;
	void GetShaderData(const PlanetGeoPassData& data);


private:

	UniformData uniforms{};

};

