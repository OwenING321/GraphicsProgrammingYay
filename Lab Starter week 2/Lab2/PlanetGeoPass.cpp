#include "PlanetGeoPass.h"

void PlanetGeoPass::LinkUniforms()
{

	std::cout << "Linking geo Plant Shader Uniforms" << std::endl;

	uniforms.modelLoc = glGetUniformLocation(ID(), "model");
	uniforms.lavaTextureLoc = glGetUniformLocation(ID(), "lavaTexture");
	uniforms.camPosLoc = glGetUniformLocation(ID(), "camPos");
	uniforms.fogColorLoc = glGetUniformLocation(ID(), "fogColor");
	uniforms.maxDistLoc = glGetUniformLocation(ID(), "maxDist");
	uniforms.minDistLoc = glGetUniformLocation(ID(), "minDist");
	uniforms.timeLoc = glGetUniformLocation(ID(), "time");
}

void PlanetGeoPass::GetShaderData(const PlanetGeoPassData& data)
{
	glUniformMatrix4fv(uniforms.modelLoc, 1, GL_FALSE, glm::value_ptr(data.model));
	glUniform1i(uniforms.lavaTextureLoc, 0);

	glUniform1f(uniforms.timeLoc, data.time);
	glUniform3fv(uniforms.camPosLoc, 1, glm::value_ptr(data.camPos));
	glUniform1f(uniforms.maxDistLoc, data.maxDist);
	glUniform1f(uniforms.minDistLoc, data.minDist);
	glUniform3fv(uniforms.fogColorLoc, 1, glm::value_ptr(data.fogColor));
}