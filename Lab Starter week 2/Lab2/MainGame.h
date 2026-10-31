#pragma once
#include <SDL\SDL.h>
#include <GL/glew.h>
#include <glm/glm.hpp>
#include "Display.h" 
#include "Shader.h"
#include "Mesh.h"
#include "Texture.h"
#include "transform.h"
#include "SkyBox.h"
#include "GameObject.h"
#include "FBO.h"
#include "MACROS.h"

enum class GameState{PLAY, EXIT};

struct CameraData
{
	glm::mat4 view; //offset 0
	glm::mat4 projection; //offset 64
	glm::vec3 pos; //offset 128
	float pad; //offset 140
};

static_assert(sizeof(CameraData) == 144, "camera does not match std140");

struct Light
{
	glm::vec3 pos;
	float radius;

	glm::vec3 color;
	float intensity;

};
static_assert(sizeof(Light) == 32, "light does not match std430");


class MainGame
{
public:
	MainGame();
	~MainGame();

	void objTransform();

	void run();

private:
	std::vector<Shader*> shaders;
	std::vector<Shader*> FBOShaders;

	void linkADS(const GameObject& obj);
	void linkGeo(const GameObject& obj);
	void linkEMapping(const GameObject& obj);
	void linkLighting(const GameObject& obj);

	void DrawObjects(const GameObject& obj, const Camera& camera);
	void linkNoise(const GameObject& obj);
	void linkSun(const GameObject& obj);
	void initSystems();
	void processInput();
	void gameLoop();
	void drawGame();
	void initObjects();
	void initTextures();
	void initCameraData();
	void initLightData();
	void GetCameraData();
	void GetLightData();
	void initShaders();
	void RenderFBO();
	void KeyInput();
	void ChangeFBOShader();
	void UpdateCounter();
	void FineTuneVariables();

	bool sunMoonCheck();

	GLuint cameraUBO;
	GLuint lightSSBO;
	std::vector<Light> lights;
	int lightCount;
	Shader* lightShader;

	//USE SSBO BASED PARTICLE SYSTEM FOR EXPLODING PLANET IDEA

	Display* _gameDisplay;
	GameState _gameState;
	FBO fbo;

	GameObject monkey;
	GameObject ball;
	GameObject sun;
	GameObject moon;
	GameObject planet;
	GameObject otherPlanet;
	GameObject explodingPlanet;

	Camera myCamera;
	Camera fboCamera;
	Skybox skybox;

	Texture* texture;
	Texture* rockTexture;
	Texture* bumpMapTexture;
	Texture* lavaTexture;
	Texture* noiseTexture;
	Texture* whiteTexture;

	Shader* ADS;
	Shader* eMapShader;
	Shader* geoShader;
	Shader* FBOShader;
	Shader* FBOgreyScaleShader;
	Shader* FBOinversionShader;
	Shader* FBOshakeShader;
	Shader* FBOsharpenShader;
	Shader* noiseShader;
	Shader* sunShader;
	Shader* FBOglowShader;

	Transform transform;


	//FBO


	Uint64 frameStart;
	float counter;
	int FBOshaderCounter = 0;
	bool previousTabState = false;

	//space

	float rimLightIntensity = 8.4;
	float rimThickness = 7.0;

	glm::vec3 sunPos =
	{
		-49.0f,
		21.0f,
		-31.0f
	};

	glm::vec3 sunPosXchanger = glm::vec3(1, 0, 0);
	glm::vec3 sunPosYchanger = glm::vec3(0, 1, 0);
	glm::vec3 sunPosZchanger = glm::vec3(0, 0, 1);
};



