
#pragma once
#include "Shader.h"
#include <glm/detail/type_vec.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <SDL\SDL.h>
#include <GL/glew.h>
#include <glm/glm.hpp>

struct StarMoveData
{
	float time;
	float dt;             // seconds since last frame
	unsigned int objectCount;
	float halfSide;       // x and z stay within +-halfSide
	float boxHeight;      // y stays within 0..boxHeight

};

class StarMove : public Shader
{
public:

	struct UniformData
	{

		GLint sunTextureLoc;
		GLint glowIntensityLoc;
		GLint modelLoc;

		GLint moveTimeLoc;
		GLint moveDtLoc;
		GLint moveCountLoc;
		GLint moveHalfSideLoc;
		GLint moveBoxHeightLoc;


	};

	void LinkUniforms() override;
	void GetShaderData(const StarMoveData& data);


private:

	UniformData uniforms;

};

