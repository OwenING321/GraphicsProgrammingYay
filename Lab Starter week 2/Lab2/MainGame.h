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
#include "gBuffer.h"
#include "MACROS.h"
#include "PlanetShader.h"
#include "BloomShader.h"
#include "ObjectShader.h"
#include "GeoShader.h"
#include "PlanetGeoPass.h"
#include "PlanetLightPass.h"
#include "SunGeoPass.h"
#include "starMove.h"
#include "InstancedStarGeoPass.h"
#include "Consts.h"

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

enum class DrawMode
{
	CPU_UPDATE = 1,    
	COMPUTE_MOVE = 2, 
	COMPUTE_BLOOM = 3

};

enum class FinalPass
{
	NONE = 0,
	BLOOM = 1, 
	EFFECTS = 2,
	ADVEFFECTS = 3,
	GEOMETRY = 4
};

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
	std::vector<Shader*> RenderShaders;
	std::vector<glm::vec3> atmosphereColors =
	{
		glm::vec3(0.8, 0.3, 0.4), //orangish
		glm::vec3(0.2, 0.5, 0.9), //blue
		glm::vec3(0.5, 0.4, 0.65), //purple
		glm::vec3(1.0), //white
		glm::vec3(0.2, 0.8, 0.7), // Teal
		glm::vec3(0.9, 0.7, 0.2), // Golden yellow
		glm::vec3(0.3, 0.8, 0.4), // Emerald green
		glm::vec3(0.2, 0.3, 0.6), // Deep navy
		


	};

	void linkADS(const GameObject& obj);
	void linkGeo(const GameObject& obj);
	void linkEMapping(const GameObject& obj);
	void linkLighting(const GameObject& obj);

	void DrawObjects(const GameObject& obj, const Camera& camera);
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
	void recordFrameTime();
	void LayoutGrid();
	void DrawPerObject(const GameObject& obj);
	void DrawInstanced(const GameObject& obj);
	bool sunMoonCheck();
	void UpdateCameraBuffer();
	void BeginTimer(GLuint* queries);
	void EndTimer();
	void initGPUBuffers();
	double ReadTimer(GLuint* queries);
	void UploadTransforms();
	void DispatchMove();
	void RenderBloom();
	void DispatchBloom();
	void initSceneTarget();

	void DispatchTerrain();
	void initTerrain();
	void DrawTerrain();


	void SetStaticUniforms(const GameObject& obj);
	void SetTerrainParameters();
	void DrawToneMap();
	void DrawBloom();
	void DrawScreenEffects();

	void ChangeRenderShader();
	
	void setObjectParametersDynamic(const GameObject& obj);
	void setObjectParametersStatic();
	void setPlanetParametersStatic();
	void setPlanetParametersDynamic(const GameObject& obj);
	void setGeoParametersDynamic(const GameObject& obj);
	void setGeoParametersStatic();
	void setBloomParametersDynamic(); //screen Shader, not object shader so no pass needed
	void setBloomParametersStatic();
	void setDeferredLightParametersDynamic();
	//void setDeferredLightParametersDynamic();
	void setDeferredLightParametersStatic();
	void setStarMoveParametersDynamic();
	void setStarMoveParametersStatic();
	void DrawAdvancedEffects();
	void CacheUniforms();
	void RenderDeferredScene();

	void DeferredGeometryPass();
	void DeferredLightPass();
	void DrawDeferredObject(const GameObject& obj, Shader& shader);
	void DispatchStars();
	void ChangeAtmosphereColor();
	void initCameras();

	GLuint cameraUBO;
	GLuint lightSSBO;
	std::vector<Light> lights;
	int sunlightCount;
	int shootingStarCount;
	Shader* lightShader;

	//USE SSBO BASED PARTICLE SYSTEM FOR EXPLODING PLANET IDEA

	Display* _gameDisplay;
	GameState _gameState;

	GameObject eMapMonkey;
	GameObject explodingMonkey;
	GameObject ball;
	GameObject sun;
	GameObject lightMarker;
	GameObject moon;
	GameObject planet;
	GameObject hugePlanet;

	GameObject otherPlanet;
	GameObject smallPlanet;
	GameObject explodingPlanet;

	GameObject InstancedObject;
	GameObject thousandBalls;
	GameObject shootingStars;

	Camera myCamera;
	Camera fboCamera1;
	Camera fboCamera2;
	Skybox skybox;
	Skybox fboSkybox;

	Texture* texture = nullptr;
	Texture* rockTexture = nullptr;
	Texture* bumpMapTexture = nullptr;
	Texture* lavaTexture = nullptr;
	Texture* noiseTexture = nullptr;
	Texture* whiteTexture = nullptr;
	Texture* skyBoxTexture = nullptr;
	Texture* moonTexture = nullptr;

	Shader* ADS = nullptr;
	Shader* eMapShader = nullptr;
	Shader* geoShader = nullptr;
	Shader* FBOShader = nullptr;
	Shader* FBOgreyScaleShader = nullptr;
	Shader* FBOinversionShader = nullptr;
	Shader* FBOshakeShader = nullptr;
	Shader* FBOsharpenShader = nullptr;
	Shader* noiseShader = nullptr;
	Shader* sunShader = nullptr;
	Shader* FBOglowShader = nullptr;
	Shader* bloomCombineShader = nullptr;

	BloomShader bloomComputeShader;
	BloomShaderData bloomData;

	PlanetShader planetShader;
	PlanetShaderData planetData;

	ObjectShader objectShader;
	ObjectShaderData objectData;

	//Deferred Rendering Shaders ->
	GeoShader geoPassShader; 
	GeoShaderData geoData;

	//Deferred Light Pass
	DeferredLightPassShader deferredLightPass;
	DeferredLightPassData deferredLightPassData;

	//Planet Deferred Shaders ->
	PlanetGeoPass planetGeoPass;
	PlanetGeoPassData planetGeoPassData;
	//Sun Deferred Shader ->
	SunGeoPass sunGeoPass;
	SunGeoPassData sunGeoPassData;
	// Move Shader ->
	StarMove starMove;
	StarMoveData starMoveData;
	//Star Shader ->
	InstancedStarGeoPass starGeoPass;
	InstancedStarGeoPassData starGeoPassData;

	Shader* terrainShader;

	Shader* drawTerrainShader;

	Mesh* terrainMesh;

	Transform transform;

	Shader* toneMapShader;

	//FBO

	float counter;
	int FBOshaderCounter = 0;
	bool previousFBOState = false;

	int renderCounter = 0;
	bool previousRenderState = false;

	float colorCounter;
	bool previousAtmosphereColor = false;

	glm::vec3 sunPos =
	{
		0.0f,0.0f,0.0f
	};

	glm::vec3 sunPosXchanger = glm::vec3(1, 0, 0);
	glm::vec3 sunPosYchanger = glm::vec3(0, 1, 0);
	glm::vec3 sunPosZchanger = glm::vec3(0, 0, 1);


	//LAB 8 / 9 

	Shader* instancedShader;               // instanced.vert + object.frag, task 2
	Shader* moveShader;              // 1 = per object, 2 = instanced
	int objectCount;

	std::vector<glm::vec4> positions;     // one array per field, index = object
	std::vector<glm::vec4> velocities;     
	std::vector<glm::mat4> transforms;    // rebuilt every frame

	GLuint positionSSBO; // binding 3
	GLuint velocitySSBO; // binding 4
	GLint moveTimeLoc, moveDtLoc, moveCountLoc, moveHalfSideLoc, moveBoxHeightLoc;   // moveShader uniforms - looked up once
	float deltaSeconds;

	GLint modelLocation;                  // task 1
	GLuint modelSSBO;                     // task 2

	GLuint drawTimer[2];
	GLuint computeTimer[2];

	DrawMode mode;
	unsigned int frameIndex;
	Uint64 frameStart;
	double updateMsTotal, submitMsTotal, frameMsTotal;

	double computeMsTotal, drawMsTotal;  
	int framesTimed;

	bool terrainOn;
	GLuint heightTexture;
	GLint terrainTimeLoc;
	FBO sceneFBO;
	FBO msaaFBO;
	gBuffer GBuffer;
	bool msaaOn = false;

	GLuint emptyVAO;
	GLuint exposureLoc;
	int toneMapExposure = 1;

	glm::vec3 sunLightColor = glm::vec3(1.0, 0.929, 0.141); 
	glm::vec3 shootingStarLightColor = glm::vec3(0.0, 0.0, 1.0);

	bool gBufferOn;
	bool bloomOn;
	bool toneMapOn;

	FinalPass switchMode;

	static double msSince(Uint64 then) {

		return (SDL_GetPerformanceCounter() - then) * 1000.0 / SDL_GetPerformanceFrequency();
	}

};



