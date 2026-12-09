#include "PlanetLightPass.h"

void DeferredLightPassShader::LinkUniforms()
{
	std::cout << "Linking PLANET LIGHTING Shader Uniforms" << std::endl;

	uniforms.gNormalLoc = glGetUniformLocation(ID(), "gNormal");
	std::cout << "gNormalLoc: "
		<< uniforms.gNormalLoc
		<< std::endl;

	uniforms.gPositionLoc = glGetUniformLocation(ID(), "gPosition");

	std::cout << "gPositionLoc: "
		<< uniforms.gPositionLoc
		<< std::endl;


	uniforms.gAlbedoLoc = glGetUniformLocation(ID(), "gAlbedoSpec");

	std::cout << "gAlbedoLoc: "
		<< uniforms.gAlbedoLoc
		<< std::endl;

	uniforms.gEmissionLoc = glGetUniformLocation(ID(), "gEmission");

	uniforms.gDepthLoc = glGetUniformLocation(ID(), "gDepth");
	std::cout << "depth: "
		<< uniforms.gDepthLoc
		<< std::endl;
	uniforms.ambientLoc = glGetUniformLocation(ID(), "AMBIENT");
	uniforms.shininessLoc = glGetUniformLocation(ID(), "SHININESS");
	

	uniforms.atmosphereColorLoc = glGetUniformLocation(ID(), "atmosphereColor");
	uniforms.rimLightIntensityLoc = glGetUniformLocation(ID(), "rimLightIntensity");
	uniforms.rimThicknessLoc = glGetUniformLocation(ID(), "rimThickness");
	uniforms.SpecStrLoc = glGetUniformLocation(ID(), "SPECULAR_STRENGTH");
	uniforms.lightCountLoc = glGetUniformLocation(ID(), "lightCount");
	uniforms.starLightCountLoc = glGetUniformLocation(ID(), "starLightCount");

	uniforms.hugePlanetPos = glGetUniformLocation(ID(), "hugePlanetPos");

}

void DeferredLightPassShader::GetShaderData(const DeferredLightPassData& data)
{
	glUniform1i(uniforms.gPositionLoc, 0);
	glUniform1i(uniforms.gNormalLoc, 1);
	glUniform1i(uniforms.gAlbedoLoc, 2);
	glUniform1i(uniforms.gEmissionLoc, 3);
	glUniform1i(uniforms.gDepthLoc, 4);

	glUniform1i(uniforms.starLightCountLoc, data.starLightCount);

	glUniform1i(uniforms.lightCountLoc, data.lightCount);

	glUniform1f(uniforms.ambientLoc, data.ambient);
	glUniform1f(uniforms.shininessLoc, data.shininess);
	glUniform1f(uniforms.SpecStrLoc, data.specularStrength);

	glUniform1f(uniforms.rimThicknessLoc, data.rimThickness);
	glUniform1f(uniforms.rimLightIntensityLoc, data.rimLightIntensity);

	glUniform3fv(uniforms.atmosphereColorLoc, 1, glm::value_ptr(data.atmosphereColor));
	glUniform3fv(uniforms.hugePlanetPos, 1, glm::value_ptr(data.hugePlanetPos));

}