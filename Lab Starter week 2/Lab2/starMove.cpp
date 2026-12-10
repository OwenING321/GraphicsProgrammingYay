#include "starMove.h"

void StarMove::LinkUniforms()
{
	uniforms.moveDtLoc = glGetUniformLocation(ID(), "dt");

}

void StarMove::GetShaderData(const StarMoveData& data)
{
	glUniform1f(uniforms.moveDtLoc, data.dt);
}