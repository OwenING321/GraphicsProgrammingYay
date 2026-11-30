#include "GeoShader.h"

void GeoShader::LinkUniforms() 
{

	std::cout << "Linking geo Shader Uniforms" << std::endl;

	uniforms.modelLoc = glGetUniformLocation(ID(), "model");
	uniforms.lavaTextureLoc = glGetUniformLocation(ID(), "lavaTexture");
}

void GeoShader::GetShaderData(const GeoShaderData& data) 
{
	glUniformMatrix4fv(uniforms.modelLoc, 1, GL_FALSE, glm::value_ptr(data.model));
	glUniform1i(uniforms.lavaTextureLoc, 0);
}