#pragma once

#include "transform.h"

class Mesh;
class Shader;
class Texture;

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