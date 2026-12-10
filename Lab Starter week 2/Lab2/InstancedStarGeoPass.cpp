#include "InstancedStarGeoPass.h"

void InstancedStarGeoPass::LinkUniforms()
{
	uniforms.sunTextureLoc = glGetUniformLocation(ID(), "sunTexture");
	uniforms.modelLoc = glGetUniformLocation(ID(), "model");
}

void InstancedStarGeoPass::GetShaderData(const InstancedStarGeoPassData& data)
{
	glUniform1i(uniforms.sunTextureLoc, 0);
	glUniformMatrix4fv(uniforms.modelLoc, 1, GL_FALSE, glm::value_ptr(data.model));
}