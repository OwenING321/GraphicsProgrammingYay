#pragma once
#include "Shader.h"
#include <glm/detail/type_vec.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <SDL\SDL.h>
#include <GL/glew.h>
#include <glm/glm.hpp>

struct DeferredLightPassData {

	float ambient;
	float shininess;
	float specularStrength;
	float rimLightIntensity;
	float rimThickness;
	glm::vec3 atmosphereColor;
	glm::vec3 hugePlanetPos;
	int lightCount;
	int starLightCount;
};

class DeferredLightPassShader : public Shader
{

public:

	struct UniformData
	{

		GLint gNormalLoc;
		GLint gPositionLoc;
		GLint gAlbedoLoc;
		GLint gEmissionLoc;
		GLint gDepthLoc;

		GLint starLightCountLoc;
		GLint ambientLoc;
		GLint shininessLoc;
		GLint SpecStrLoc;
		GLint rimLightIntensityLoc;//
		GLint rimThicknessLoc; //
		GLint atmosphereColorLoc;
		GLint lightCountLoc;
		GLint hugePlanetPos;
	};

	void LinkUniforms() override;
	void GetShaderData(const DeferredLightPassData& data);
	

private:
	UniformData uniforms;
};

