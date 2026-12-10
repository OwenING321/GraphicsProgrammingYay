#include "PlanetShader.h"

void PlanetShader::LinkUniforms() {

	std::cout << "Linking Planet Shader Uniforms" << std::endl;

	uniforms.sunPosLoc = glGetUniformLocation(ID(), "sunPos");

	uniforms.modelLoc = glGetUniformLocation(ID(), "model");

	uniforms.camPosLoc = glGetUniformLocation(ID(), "camPos");

	uniforms.planetColorLoc = glGetUniformLocation(ID(), "planetColor");

	uniforms.rimLightIntensityLoc = glGetUniformLocation(ID(), "rimLightIntensity");

	uniforms.rimThicknessLoc = glGetUniformLocation(ID(), "rimThickness");

	uniforms.fogColorLoc = glGetUniformLocation(ID(), "fogColor");

	uniforms.maxDistLoc = glGetUniformLocation(ID(), "maxDist");

	uniforms.minDistLoc = glGetUniformLocation(ID(), "minDist");

	uniforms.timeLoc = glGetUniformLocation(ID(), "time");

	uniforms.lavaTextureLoc = glGetUniformLocation(ID(), "lavaTexture");

	uniforms.noiseTextureLoc = glGetUniformLocation(ID(), "noiseTexture");

	uniforms.lightStrengthLoc = glGetUniformLocation(ID(), "lightStrength");

}

void PlanetShader::GetShaderData(const PlanetShaderData& data) {

	glUniform3fv(uniforms.sunPosLoc, 1, glm::value_ptr(data.sunPosition));
	glUniform3fv(uniforms.planetColorLoc, 1, glm::value_ptr(data.planetColor));
	glUniformMatrix4fv(uniforms.modelLoc, 1, GL_FALSE ,glm::value_ptr(data.model));
	glUniform3fv(uniforms.camPosLoc, 1, glm::value_ptr(data.camPos));
	glUniform1f(uniforms.rimLightIntensityLoc, data.rimLightIntensity);
	glUniform1f(uniforms.rimThicknessLoc, data.rimThickness);
	glUniform3fv(uniforms.fogColorLoc, 1, glm::value_ptr(data.fogColor));
	glUniform1f(uniforms.maxDistLoc, data.maxDist);
	glUniform1f(uniforms.minDistLoc, data.minDist);
	glUniform1f(uniforms.timeLoc, data.time);
	glUniform1f(uniforms.lightStrengthLoc, data.lightStrength);
	

	glUniform1i(uniforms.lavaTextureLoc, 0);
	glUniform1i(uniforms.noiseTextureLoc, 1);
}