#include "PlanetShader.h"


void PlanetShader::LinkUniforms() {

	uniforms.sunPosLoc = glGetUniformLocation(ID(), "sunPos");
	uniforms.modelLoc = glGetUniformLocation(ID(), "model");

	uniforms.planetColor = glGetUniformLocation(ID(), "planetColor");
	uniforms.rimLightIntensityLoc = glGetUniformLocation(ID(), "rimLightIntensity");
	uniforms.rimThicknessLoc = glGetUniformLocation(ID(), "rimThickness");

	uniforms.fogDensityLoc = glGetUniformLocation(ID(), "fogDensity");
	uniforms.fogColorLoc = glGetUniformLocation(ID(), "fogColor");

	uniforms.maxDistLoc = glGetUniformLocation(ID(), "maxDist");
	uniforms.minDistLoc = glGetUniformLocation(ID(), "minDist");

	uniforms.timeLoc = glGetUniformLocation(ID(), "time");

}

void PlanetShader::GetShaderData(const PlanetShaderData& data) {

	glUniform3fv(uniforms.sunPosLoc, 1, glm::value_ptr(data.sunPosition));
	glUniform1f(uniforms.rimLightIntensityLoc, data.rimLightIntensity);
	glUniform1f(uniforms.rimThicknessLoc, data.rimThickness);
	glUniform1f(uniforms.fogDensityLoc, data.fogDensity);
	glUniform3fv(uniforms.fogColorLoc, 1, glm::value_ptr(data.fogColor));
	glUniform1f(uniforms.maxDistLoc, data.maxDist);
	glUniform1f(uniforms.minDistLoc, data.minDist);
	glUniform1f(uniforms.timeLoc, data.time);
}