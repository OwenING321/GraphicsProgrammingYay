#include "InstancedStarGeoPass.h"

void InstancedStarGeoPass::LinkUniforms()
{
	uniforms.glowIntensityLoc = glGetUniformLocation(ID(), "glowIntensity");
	uniforms.sunTextureLoc = glGetUniformLocation(ID(), "sunTexture");
	uniforms.modelLoc = glGetUniformLocation(ID(), "model");
}

void InstancedStarGeoPass::GetShaderData(const InstancedStarGeoPassData& data)
{
	glUniform1i(uniforms.sunTextureLoc, 0);
	glUniform1f(uniforms.glowIntensityLoc, data.glowIntensity);
	glUniformMatrix4fv(uniforms.modelLoc, 1, GL_FALSE, glm::value_ptr(data.model));
}