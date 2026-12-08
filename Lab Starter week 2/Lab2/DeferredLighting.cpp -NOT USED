#include "DeferredLighting.h"

void DeferredLighting::LinkUniforms()
{

	std::cout << "Linking LIGHTING Shader Uniforms" << std::endl;

	uniforms.gNormalLoc = glGetUniformLocation(ID(), "gNormal");
	uniforms.gAlbedoLoc = glGetUniformLocation(ID(), "gAlbedoSpec");
	uniforms.gPositionLoc = glGetUniformLocation(ID(), "gPosition");

	uniforms.ambientLoc = glGetUniformLocation(ID(), "AMBIENT");
	uniforms.shininessLoc = glGetUniformLocation(ID(), "SHININESS");
	uniforms.SpecStrLoc = glGetUniformLocation(ID(), "SPECULAR_STRENGTH");

	uniforms.lightCountLoc = glGetUniformLocation(ID(), "lightCount");



}

void DeferredLighting::GetShaderData(const LightingShaderData& data)
{
	glUniform1i(uniforms.gPositionLoc, 0);
	glUniform1i(uniforms.gNormalLoc, 1);
	glUniform1i(uniforms.gAlbedoLoc, 2);

	glUniform1i(uniforms.lightCountLoc, data.lightCount);

	glUniform1f(uniforms.ambientLoc, data.ambient);
	glUniform1f(uniforms.shininessLoc, data.shininess);
	glUniform1f(uniforms.SpecStrLoc, data.specularStrength);



}