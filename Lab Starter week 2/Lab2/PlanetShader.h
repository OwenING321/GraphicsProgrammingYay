#pragma once
#include "Shader.h"
#include <glm/detail/type_vec.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <SDL\SDL.h>
#include <GL/glew.h>
#include <glm/glm.hpp>

struct PlanetShaderData {

	glm::vec3 sunPosition;
	glm::vec3 camPos;
	glm::vec3 planetColor;
	glm::mat4 model;
	float rimLightIntensity;
	float rimThickness;
	float lightStrength;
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
		GLint camPosLoc;

		GLint planetColorLoc;
		GLint rimLightIntensityLoc;
		GLint rimThicknessLoc;

		GLint fogDensityLoc;
		GLint fogColorLoc;

		GLint maxDistLoc;
		GLint minDistLoc;

		GLint timeLoc;
		GLint lavaTextureLoc;
		GLint noiseTextureLoc;
		GLint lightStrengthLoc;

	};

	void LinkUniforms() override;
	void GetShaderData(const PlanetShaderData& data);

private:

	UniformData uniforms;


};