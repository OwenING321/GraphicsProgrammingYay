#include "ObjectShader.h"


void ObjectShader::LinkUniforms()
{
	uniforms.modelLoc = glGetUniformLocation(ID(), "model");
	uniforms.lightStrengthLoc = glGetUniformLocation(ID(), "lightStrength");

}
void ObjectShader::GetShaderData(const ObjectShaderData& data)
{
	glUniform1f(uniforms.lightStrengthLoc, data.lightStrength);
	glUniformMatrix4fv(uniforms.modelLoc, 1, GL_FALSE, glm::value_ptr(data.model));
}