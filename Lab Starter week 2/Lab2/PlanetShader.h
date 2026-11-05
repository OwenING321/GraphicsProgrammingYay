#pragma once
#include "Shader.h"
#include <glm/detail/type_vec.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <SDL\SDL.h>
#include <GL/glew.h>
#include <glm/glm.hpp>

struct PlanetShaderData {

	glm::vec3 sunPosition;
	glm::vec3 planetColor;
	float rimLightIntensity;
	float rimThickness;
	float time;
	float fogDensity;
	glm::vec3 fogColor;
	float maxDist;
	float minDist;

};

class PlanetShader : public Shader 
{

	
public:


	struct UniformData 
	{
		
		GLint modelLoc;
		GLint sunPosLoc;

		GLuint planetColor;
		GLuint rimLightIntensityLoc;
		GLint rimThicknessLoc;

		GLint fogDensityLoc;
		GLint fogColorLoc;

		GLint maxDistLoc;
		GLint minDistLoc;

		GLint timeLoc;

	};

	void LinkUniforms() override;
	void GetShaderData(const PlanetShaderData& data);

private:

	
	UniformData uniforms;

	

};