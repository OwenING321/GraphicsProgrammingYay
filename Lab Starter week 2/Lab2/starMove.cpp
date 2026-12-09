#include "starMove.h"

void StarMove::LinkUniforms()
{
	uniforms.moveTimeLoc = glGetUniformLocation(ID(), "time");
	std::cout << "moveTimeLoc:" << uniforms.moveTimeLoc << std::endl;

	uniforms.moveDtLoc = glGetUniformLocation(ID(), "dt");
	std::cout << "moveDtLoc:" << uniforms.moveDtLoc << std::endl;
	uniforms.moveCountLoc = glGetUniformLocation(ID(), "objectCount");
	std::cout << "moveCountLoc:" << uniforms.moveCountLoc << std::endl;
	uniforms.moveHalfSideLoc = glGetUniformLocation(ID(), "halfSide");
	std::cout << "moveHalfSideLoc:" << uniforms.moveHalfSideLoc << std::endl;
	uniforms.moveBoxHeightLoc = glGetUniformLocation(ID(), "boxHeight");
	std::cout << "moveHalfSideLoc:" << uniforms.moveHalfSideLoc << std::endl;
}

void StarMove::GetShaderData(const StarMoveData& data)
{
	
	glUniform1f(uniforms.moveTimeLoc, data.time);

	glUniform1f(uniforms.moveDtLoc, data.dt);
	glUniform1f(uniforms.moveCountLoc, data.objectCount);
	glUniform1f(uniforms.moveHalfSideLoc, data.halfSide);
	glUniform1f(uniforms.moveBoxHeightLoc, data.boxHeight);
}