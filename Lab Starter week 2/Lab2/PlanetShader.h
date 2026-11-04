#pragma once
#include "ShaderLink.h"
#include <glm/detail/type_vec.hpp>

class PlanetShader : ShaderLink 
{


public:

	struct UniformData 
	{
		


	};

	void LinkUniforms() override;

private:

	
	UniformData uniforms;

	

};