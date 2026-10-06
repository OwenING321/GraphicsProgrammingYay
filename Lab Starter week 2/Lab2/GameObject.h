#pragma once

#include "Mesh.h"
#include "Shader.h"
#include "Texture.h"



enum class ShaderType {
	ADS, GEO, EMAP
};

class GameObject {

public:


	Mesh* mesh;
	Shader* shader;
	Transform transform;

	Texture* diffuse;
	Texture* normalMap;

	ShaderType shaderType;

protected:


};