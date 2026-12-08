#include "SunGeoPass.h"

void SunGeoPass::LinkUniforms()
{

	std::cout << "Linking geo Sun Shader Uniforms" << std::endl;

	uniforms.glowIntensityLoc = glGetUniformLocation(ID(), "glowIntensity");
	uniforms.sunTextureLoc = glGetUniformLocation(ID(), "sunTexture");
	uniforms.modelLoc = glGetUniformLocation(ID(), "model");
	std::cout << "checking...";

	std::cout << "sunTextureLoc: "
		<< uniforms.sunTextureLoc
		<< std::endl;

	std::cout << "glowIntensityLoc: "
		<< uniforms.glowIntensityLoc
		<< std::endl;

	std::cout << "modelLoc: "
		<< uniforms.modelLoc
		<< std::endl;

	

}

void SunGeoPass::GetShaderData(const SunGeoPassData& data)
{

	glUniform1i(uniforms.sunTextureLoc, 0);
	glUniform1f(uniforms.glowIntensityLoc, data.glowIntensity);
	glUniformMatrix4fv(uniforms.modelLoc, 1, GL_FALSE, glm::value_ptr(data.model));
}