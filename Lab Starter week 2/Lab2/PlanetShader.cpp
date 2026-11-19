#include "PlanetShader.h"


void PlanetShader::LinkUniforms() {

	std::cout << "Linking Planet Shader Uniforms" << std::endl;

	uniforms.sunPosLoc = glGetUniformLocation(ID(), "sunPos");
	std::cout << "sunPosLoc: "
		<< uniforms.sunPosLoc
		<< std::endl;
	uniforms.modelLoc = glGetUniformLocation(ID(), "model");
	std::cout << "modelLoc: "
		<< uniforms.modelLoc
		<< std::endl;
	uniforms.camPosLoc = glGetUniformLocation(ID(), "camPos");
	std::cout << "camPosLoc: "
		<< uniforms.camPosLoc
		<< std::endl;
	uniforms.planetColorLoc = glGetUniformLocation(ID(), "planetColor");
	std::cout << "planetColorLoc: "
		<< uniforms.planetColorLoc					
		<< std::endl;
	uniforms.rimLightIntensityLoc = glGetUniformLocation(ID(), "rimLightIntensity");
	std::cout << "rimLightIntensityLoc: "
		<< uniforms.rimLightIntensityLoc
		<< std::endl;
	uniforms.rimThicknessLoc = glGetUniformLocation(ID(), "rimThickness");
	std::cout << "rimThicknessLoc: "
		<< uniforms.rimThicknessLoc
		<< std::endl;
	uniforms.fogDensityLoc = glGetUniformLocation(ID(), "fogDensity");
	std::cout << "fogDensityLoc: "
		<< uniforms.fogDensityLoc
		<< std::endl;
	uniforms.fogColorLoc = glGetUniformLocation(ID(), "fogColor");
	std::cout << "fogColorLoc: "
		<< uniforms.fogColorLoc
		<< std::endl;
	uniforms.maxDistLoc = glGetUniformLocation(ID(), "maxDist");
	std::cout << "maxDistLoc: "
		<< uniforms.maxDistLoc
		<< std::endl;
	uniforms.minDistLoc = glGetUniformLocation(ID(), "minDist");
	std::cout << "minDistLoc: "
		<< uniforms.minDistLoc
		<< std::endl;

	uniforms.timeLoc = glGetUniformLocation(ID(), "time");
	std::cout << "timeLoc: "
		<< uniforms.timeLoc
		<< std::endl;
	uniforms.lavaTextureLoc = glGetUniformLocation(ID(), "lavaTexture");
	std::cout << "lavaTextureLoc: "
		<< uniforms.lavaTextureLoc
		<< std::endl;
	uniforms.noiseTextureLoc = glGetUniformLocation(ID(), "noiseTexture");
	std::cout << "noiseTextureLoc: "
		<< uniforms.noiseTextureLoc
		<< std::endl;
	uniforms.lightStrengthLoc = glGetUniformLocation(ID(), "lightStrength");

}

void PlanetShader::GetShaderData(const PlanetShaderData& data) {

	glUniform3fv(uniforms.sunPosLoc, 1, glm::value_ptr(data.sunPosition));
	glUniform3fv(uniforms.planetColorLoc, 1, glm::value_ptr(data.planetColor));
	glUniformMatrix4fv(uniforms.modelLoc, 1, GL_FALSE ,glm::value_ptr(data.model));
	glUniform3fv(uniforms.camPosLoc, 1, glm::value_ptr(data.camPos));
	glUniform1f(uniforms.rimLightIntensityLoc, data.rimLightIntensity);
	glUniform1f(uniforms.rimThicknessLoc, data.rimThickness);
	glUniform1f(uniforms.fogDensityLoc, data.fogDensity);
	glUniform3fv(uniforms.fogColorLoc, 1, glm::value_ptr(data.fogColor));
	glUniform1f(uniforms.maxDistLoc, data.maxDist);
	glUniform1f(uniforms.minDistLoc, data.minDist);
	glUniform1f(uniforms.timeLoc, data.time);
	glUniform1f(uniforms.lightStrengthLoc, data.lightStrength);
	

	glUniform1i(uniforms.lavaTextureLoc, 0);
	glUniform1i(uniforms.noiseTextureLoc, 1);
}