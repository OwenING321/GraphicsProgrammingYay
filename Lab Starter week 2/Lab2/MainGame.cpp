#include "MainGame.h"
#include "Camera.h"
#include <iostream>
#include <string>
#include <cmath>

static const int MAX_OBJECT_COUNT = 1000; //64MB of matricies

static const GLuint POSITION_BINDING = 3; // binding point for position SSBO
static const GLuint VELOCITY_BINDING = 4; // binding point for velocity SSBO
static const GLuint MODEL_BINDING = 2; // binding point for model SSBO

static const int LOCAL_SIZE = 64; // invocations per workgroup. Must match local_size_x in move.comp
static const int SCREEN_WIDTH = 500;
static const int SCREEN_HEIGHT = 300;
static const float BOX_HEIGHT = 40.0f; // task 1: the objects bounce between y = 0 and this
static const float STAR_SPEED = 200.0f;
//terrain 

static const int TERRAIN_TEXTURE_SIZE = 512; // height map pixels per side
static const int IMAGE_LOCAL_SIZE = 16; // local_size_x and local_size_y 

static const int TERRAIN_GRID = 256; // grid vertices per side
static const float TERRAIN_SIZE = 400.0f; // world units per side.

static const GLuint HEIGHT_IMAGE_UNIT = 0; // "binding = 0" in terrain.comp
static const GLuint HEIGHT_TEXTURE_UNIT = 1; // "binding = 1" in terrain.vert

//Bloom

//Get some GLuint binding action in here?

MainGame::MainGame()
{
	_gameState = GameState::PLAY;
	_gameDisplay = new Display(); //new display

	switchMode = FinalPass::BLOOM;
	//mode = DrawMode::CPU_UPDATE;
	deltaSeconds = 0.0f;
	objectCount = 1000;
	frameIndex = 0;
	frameStart = 0;
	moveTimeLoc = -1;
	moveDtLoc = -1;
	moveCountLoc = -1;
	moveHalfSideLoc = -1;
	moveBoxHeightLoc = -1;
	terrainTimeLoc = -1;
}

MainGame::~MainGame()
{
	delete ADS;
	delete geoShader;
	delete FBOShader;
	delete eMapShader;
	delete moveShader;

	glDeleteBuffers(1, &modelSSBO);
	glDeleteBuffers(1, &positionSSBO);
	glDeleteBuffers(1, &velocitySSBO);

	glDeleteQueries(2, computeTimer);
	glDeleteQueries(2, drawTimer);
	glDeleteTextures(1, &heightTexture);
}

void MainGame::run()
{
	initSystems(); 
	gameLoop();
}

void MainGame::gameLoop()
{
	while (_gameState != GameState::EXIT)
	{
		processInput();
		KeyInput();

		drawGame();

	}
}

void MainGame::processInput()
{
	SDL_Event evnt;
	float sensitivity = 0.002f;

	while (SDL_PollEvent(&evnt)) //get and process events
	{
		switch (evnt.type)
		{
		case SDL_QUIT:
			_gameState = GameState::EXIT;
			break;

		case SDL_MOUSEMOTION:
			
			myCamera.RotateY(-evnt.motion.xrel * sensitivity);
			myCamera.Pitch(evnt.motion.yrel * sensitivity);
			break;

		case SDL_KEYDOWN:
		
			if (evnt.key.keysym.sym == SDLK_i) {
				myCamera.Pitch(-sensitivity);
			}
			if (evnt.key.keysym.sym == SDLK_k) {
				myCamera.Pitch(sensitivity);
			}

			if (evnt.key.keysym.sym == SDLK_j) {
				myCamera.RotateY(sensitivity);
			}

			if (evnt.key.keysym.sym == SDLK_l) {
				myCamera.RotateY(-sensitivity);
			}
			if (evnt.key.keysym.sym == SDLK_c) {
				ChangeAtmosphereColor();
			}


			if (evnt.key.keysym.sym == SDLK_1)
			{
		
				switchMode = (FinalPass)1;
			
			}
			if (evnt.key.keysym.sym == SDLK_2)
			{
				switchMode = (FinalPass)2;

			}
			if (evnt.key.keysym.sym == SDLK_3)
			{
				toneMapExposure = 1.0f;
				switchMode = (FinalPass)3;

			}
			
			if (evnt.key.keysym.sym == SDLK_g)
			{
				gBufferOn = !gBufferOn;

			}
		
			if (evnt.key.keysym.sym == SDLK_t)
			{
				terrainOn = !terrainOn;
			}

			//if (evnt.key.keysym.sym == SDLK_b)
			//{
			//	bloomOn = !bloomOn;
			//}
			if (evnt.key.keysym.sym == SDLK_m)
			{
				
				msaaOn = !msaaOn;
			}
			if (evnt.key.keysym.sym == SDLK_n)
			{

				toneMapOn = !toneMapOn;
				
			}

			if (evnt.key.keysym.sym == SDLK_9)
			{
				objectData.lightStrength += 1.0f;
				std::cout << "lightStenght = " << objectData.lightStrength;
			}
			if (evnt.key.keysym.sym == SDLK_0)
			{
				objectData.lightStrength -= 1.0f;
				std::cout << "lightStenght = " << objectData.lightStrength;
			}

			if (evnt.key.keysym.sym == SDLK_4)
			{
				toneMapExposure -= 1.0f;
				std::cout << "lightStenght = " << toneMapExposure;
			}

			if (evnt.key.keysym.sym == SDLK_5)
			{
				toneMapExposure += 1.0f;
				std::cout << "lightStenght = " << toneMapExposure;
			}
			break;
		}
	}
}

void MainGame::initSystems()
{
	_gameDisplay->initDisplay(); 

	glEnable(GL_MULTISAMPLE);

	sceneFBO.GenerateFBO();
	GBuffer.CreateGbuffer();
	msaaFBO.GenerateMSAAFBO();
	sceneFBO.initQuads();
	initTextures();
	initShaders();

	initObjects();
	

	//CACHE SHADERS		
	initGPUBuffers();
	

	/* FOR COURSEWORK ---> */myCamera.initCamera(glm::vec3(90, -10, 0), 70.0f, (float)_gameDisplay->getWidth()/_gameDisplay->getHeight(), 0.01f, 1000.0f);
	/*  LAB --->  myCamera.initCamera(glm::vec3(0.0f, 5.0f, 00.0f), 70.0f, (float)_gameDisplay->getWidth() / _gameDisplay->getHeight(), 0.01f, 1000.0f);*/
	myCamera.setLook(glm::vec3(0.0f, 0.0f, 0.0f));

	fboCamera1.initCamera(glm::vec3(0, 0, 10), 70.0f, (float)_gameDisplay->getWidth() / _gameDisplay->getHeight(), 0.01f, 1000.0f);
	fboCamera1.setLook(glm::vec3(0.0f, 0.0f, 0.0f));

	fboCamera2.initCamera(glm::vec3(0, 0, -10), 70.0f, (float)_gameDisplay->getWidth() / _gameDisplay->getHeight(), 0.01f, 1000.0f);
	fboCamera2.setLook(glm::vec3(0.0f, 0.0f, 0.0f));
	//fboCamera.Pitch(90.0f);
	LayoutGrid();

	initCameraData();
	initLightData();

	initSceneTarget();

	SetStaticUniforms(planet);
}

void MainGame::initTextures() {

	texture = new Texture();
	texture->init("..\\res\\bricks.jpg");

	rockTexture = new Texture();
	rockTexture->init("..\\res\\rock.jpg");

	bumpMapTexture = new Texture();
	bumpMapTexture->init("..\\res\\n.jpg");

	noiseTexture = new Texture();
	noiseTexture->init("..\\res\\noise.png");

	lavaTexture = new Texture();
	lavaTexture->init("..\\res\\lava.jpg");

	whiteTexture = new Texture();
	whiteTexture->init("..\\res\\white.jpg");

	moonTexture = new Texture();
	moonTexture->init("..\\res\\moonTexture.jpg");
	
	vector<std::string> faces
	{
		"..\\res\\skybox\\right.jpg",
		"..\\res\\skybox\\left.jpg",
		"..\\res\\skybox\\top.jpg",
		"..\\res\\skybox\\bottom.jpg",
		"..\\res\\skybox\\front.jpg",
		"..\\res\\skybox\\back.jpg"
	};

	fboSkybox.init(faces);

	vector<std::string> spaceFace
	{
		"..\\res\\SkyboxSpace\\space_right.png",
		"..\\res\\SkyboxSpace\\space_left.png",
		"..\\res\\SkyboxSpace\\space_top.png",
		"..\\res\\SkyboxSpace\\space_bottom.png",
		"..\\res\\SkyboxSpace\\space_front.png",
		"..\\res\\SkyboxSpace\\space_back.png"
	};
	
	skybox.init(spaceFace);
}

void MainGame::initShaders() {

	ADS = new Shader();
	ADS->init("..\\res\\ADS.vert", "..\\res\\ADS.frag");

	geoShader = new Shader();
	geoShader->init("..\\res\\shaderGeoText.vert", "..\\res\\shaderGeoText.frag", "..\\res\\shaderGeoText.geom");

	eMapShader = new Shader();
	eMapShader->init("..\\res\\eMapping.vert", "..\\res\\eMapping.frag");

	noiseShader = new Shader();
	noiseShader->init("..\\res\\noiseShader.vert", "..\\res\\noiseShader.frag");

	FBOShader = new Shader();
	FBOShader->init("..\\res\\FBOShader.vert", "..\\res\\FBOShader.frag");

	FBOgreyScaleShader = new Shader();
	FBOgreyScaleShader->init("..\\res\\FBOShader.vert", "..\\res\\GreyScalingShader.frag");

	FBOinversionShader = new Shader();
	FBOinversionShader->init("..\\res\\FBOShader.vert", "..\\res\\InversionShader.frag");

	FBOshakeShader = new Shader();
	FBOshakeShader->init("..\\res\\CameraShakeShader.vert", "..\\res\\FBOShader.frag");

	FBOsharpenShader = new Shader();
	FBOsharpenShader->init("..\\res\\FBOShader.vert", "..\\res\\FBOsharpenShader.frag");

	lightShader = new Shader();
	lightShader->init("..\\res\\lighting.vert", "..\\res\\lighting.frag");

	sunShader = new Shader();
	sunShader->init("..\\res\\sunLighting.vert", "..\\res\\sunLighting.frag");

	FBOglowShader = new Shader();
	FBOglowShader->init("..\\res\\FBOglowShader.vert", "..\\res\\FBOglowShader.frag");

	instancedShader = new Shader();
	instancedShader->init("..\\res\\instanced.vert", "..\\res\\object.frag");
	
	moveShader = new Shader();
	moveShader->initCompute("..\\res\\move.comp");

	terrainShader = new Shader();
	terrainShader->initCompute("..\\res\\terrain.comp");

	drawTerrainShader = new Shader();
	drawTerrainShader->init("..\\res\\terrain.vert", "..\\res\\object.frag");

	bloomCombineShader = new Shader();
	bloomCombineShader->init("..\\res\\FBOShader.vert", "..\\res\\BloomCombine.frag");

	toneMapShader = new Shader();
	toneMapShader->init("..\\res\\tonemap.vert", "..\\res\\tonemap.frag");

	//OWN SHADER CLASSES
	bloomComputeShader.initCompute("..\\res\\bloom.comp");
	starMove.initCompute("..\\res\\starMove.comp");
	planetShader.init("..\\res\\noiseShader.vert", "..\\res\\noiseShader.frag");
	objectShader.init("..\\res\\object.vert", "..\\res\\object.frag");
	geoPassShader.init("..\\res\\object.vert", "..\\res\\GeoPass.frag");
	planetGeoPass.init("..\\res\\object.vert", "..\\res\\PlanetGeoPass.frag");
	sunGeoPass.init("..\\res\\object.vert", "..\\res\\SunGeoPass.frag");
	starGeoPass.init("..\\res\\instanced.vert", "..\\res\\InstancedStarGeoPass.frag");

	deferredLightPass.init("..\\res\\FBOShader.vert", "..\\res\\DeferredLightingPass.frag");
	//obj shaders
	shaders.push_back(ADS);
	shaders.push_back(geoShader);
	shaders.push_back(eMapShader);
	shaders.push_back(noiseShader);
	shaders.push_back(lightShader);
	shaders.push_back(sunShader);
	shaders.push_back(instancedShader);
	shaders.push_back(drawTerrainShader);
	shaders.push_back(terrainShader);
	

	//FBO shaders
	FBOShaders.push_back(FBOShader);
	FBOShaders.push_back(FBOgreyScaleShader);
	FBOShaders.push_back(FBOinversionShader);
	FBOShaders.push_back(FBOshakeShader);
	FBOShaders.push_back(FBOsharpenShader);
	FBOShaders.push_back(FBOglowShader);

	//Render Shaders
	
	RenderShaders.push_back(toneMapShader);
	
}

void MainGame::initObjects() {

	eMapMonkey.mesh = new Mesh(); 
	eMapMonkey.mesh->loadModel("..\\res\\monkey3.obj");
	eMapMonkey.shader = eMapShader;

	explodingMonkey.mesh = new Mesh();
	explodingMonkey.mesh->loadModel("..\\res\\monkey3.obj");
	explodingMonkey.shader = geoShader;
	explodingMonkey.diffuse = lavaTexture; 

	//Planet
	planet.mesh = new Mesh();
	planet.mesh->loadModel("..\\res\\ball.obj");
	planet.shader = &planetShader;
	planet.diffuse = lavaTexture;

	//Huge Planet
	hugePlanet.mesh = new Mesh();
	hugePlanet.mesh->loadModel("..\\res\\ball.obj");
	hugePlanet.shader = &geoPassShader;
	hugePlanet.diffuse = moonTexture;

	//other Planet
	otherPlanet.mesh = new Mesh();
	otherPlanet.mesh->loadModel("..\\res\\ball.obj");
	otherPlanet.shader = &geoPassShader;
	otherPlanet.diffuse = moonTexture;

	//Sun

	sun.mesh = new Mesh();
	sun.mesh->loadModel("..\\res\\ball.obj");
	sun.shader = sunShader;
	sun.diffuse = lavaTexture;
	sun.transform.SetPos(sunPos);

	lightMarker.mesh = new Mesh();
	lightMarker.mesh->loadModel("..\\res\\ball.obj");
	lightMarker.shader = sunShader;
	lightMarker.transform.SetScale(glm::vec3(2.0f));

	//Lab 8

	thousandBalls.mesh = new Mesh();
	thousandBalls.mesh->loadModel("..\\res\\ball.obj");
	thousandBalls.shader = &objectShader;

	shootingStars.mesh = new Mesh();
	shootingStars.mesh->loadModel("..\\res\\ball.obj");
	shootingStars.shader = &starGeoPass;

	InstancedObject.mesh = new Mesh();
	InstancedObject.mesh->loadModel("..\\res\\ball.obj");
	InstancedObject.shader = instancedShader;

	terrainMesh = new Mesh();
}

void MainGame::objTransform() {

	//SET OBJECT TRANSFROMS

	//   KEY: changing X value brings object Away(+)/towards(-) based on current camera position
	//   KEY: changing Y value moves object up(+)/down(-)
	//   KEY: changing Z value moves object left(+)/right(-)based on current camera position


	eMapMonkey.transform.SetScale(glm::vec3(1.0));
	eMapMonkey.transform.SetRot(glm::vec3(0.0, counter * 1, 0.0));

	explodingMonkey.transform.SetScale(glm::vec3(1.0));
	explodingMonkey.transform.SetRot(glm::vec3(0.0, counter * 1, 0.0));

	planet.transform.SetPos(glm::vec3(cos(counter / 3) * 40.0f, 0, sin(counter / 3) * 40.0f));
	planet.transform.SetScale(glm::vec3(10.0, 10.0, 10.0));
	planet.transform.SetRot(glm::vec3(0.0, counter * 0.05, 0.0));

	otherPlanet.transform.SetPos(glm::vec3(-cos(counter / 6) * 70.0f, 0, -sin(counter / 6) * 70.0f));
	otherPlanet.transform.SetScale(glm::vec3(12.0, 12.0, 12.0));
	otherPlanet.transform.SetRot(glm::vec3(0.0, counter * 0.05, 0.0));

	hugePlanet.transform.SetPos(glm::vec3(-200.0, 130.0, 130.0));
	hugePlanet.transform.SetRot(glm::vec3(0.0, counter * 0.05, 0.0));
	hugePlanet.transform.SetScale(glm::vec3(175.0));

	sun.transform.SetRot(glm::vec3(0.0, counter * 0.1, 0.0));
	sun.transform.SetScale(glm::vec3(7.0, 7.0, 7.0));

}

void MainGame::initCameraData() {

	glCreateBuffers(1, &cameraUBO);
	glNamedBufferStorage(cameraUBO, sizeof(CameraData), nullptr, GL_DYNAMIC_STORAGE_BIT); //GL_DYNAMIC_STORAGE_BIT allows easy creation later
	glBindBufferBase(GL_UNIFORM_BUFFER, 0, cameraUBO);

}

void MainGame::initGPUBuffers()
{
	glCreateBuffers(1, &modelSSBO);
	glNamedBufferStorage(modelSSBO, MAX_OBJECT_COUNT * sizeof(glm::mat4), nullptr, GL_DYNAMIC_STORAGE_BIT);

	glCreateBuffers(1, &positionSSBO);
	glNamedBufferStorage(positionSSBO, MAX_OBJECT_COUNT * sizeof(glm::vec4), nullptr, GL_DYNAMIC_STORAGE_BIT);

	glCreateBuffers(1, &velocitySSBO);
	glNamedBufferStorage(velocitySSBO, MAX_OBJECT_COUNT * sizeof(glm::vec4), nullptr, GL_DYNAMIC_STORAGE_BIT);

	glCreateQueries(GL_TIME_ELAPSED, 2, computeTimer);
	glCreateQueries(GL_TIME_ELAPSED, 2, drawTimer);

	//Cache uniforms

	planetShader.LinkUniforms();
	objectShader.LinkUniforms();
	bloomComputeShader.LinkUniforms();
	geoPassShader.LinkUniforms();
	
	planetGeoPass.LinkUniforms();
	sunGeoPass.LinkUniforms();
	starGeoPass.LinkUniforms();
	starMove.LinkUniforms();

	deferredLightPass.Bind();
	deferredLightPass.LinkUniforms();

	setGeoParametersStatic();
	setDeferredLightParametersStatic();
	setStarMoveParametersStatic();
	setBloomParametersStatic();

	bloomOn = glGetUniformLocation(bloomCombineShader->ID(), "isBloomEnabled");
	terrainTimeLoc = glGetUniformLocation(terrainShader->ID(), "time");
	
	exposureLoc = glGetUniformLocation(toneMapShader->ID(), "exposure");

	initTerrain();

}

void MainGame::SetStaticUniforms(const GameObject& obj) //used specifically for gameObjects
{
	if (obj.shader == &objectShader) {
		setObjectParametersStatic(obj);
	}

	if (obj.shader == &planetShader) {
		setPlanetParametersStatic(obj);
	}
}

void MainGame::initTerrain() {

	glCreateTextures(GL_TEXTURE_2D, 1, &heightTexture);
	glTextureStorage2D(heightTexture, 1, GL_R32F, TERRAIN_TEXTURE_SIZE, TERRAIN_TEXTURE_SIZE);
	glTextureParameteri(heightTexture, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTextureParameteri(heightTexture, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	std::vector<Vertex> vertices(TERRAIN_GRID * TERRAIN_GRID);

	for (int j = 0; j < TERRAIN_GRID; j++)
	{
		for (int i = 0; i < TERRAIN_GRID; i++)

		{
			const float u = (float)i / (TERRAIN_GRID - 1); // 0.0 -> 1.0
			const float v = (float)j / (TERRAIN_GRID - 1);

			Vertex& vertex = vertices[j * TERRAIN_GRID + i];

			vertex.position = glm::vec3((u - 0.5f) * TERRAIN_SIZE, 0.0f, (v - 0.5f) * TERRAIN_SIZE);
			vertex.texCoord = glm::vec2(u, v);
			vertex.normal = glm::vec3(0.0f, 1.0f, 0.0f); //placeholder
		}
	}
	std::vector<unsigned int> indices;
	for (int j = 0; j < TERRAIN_GRID - 1; j++)
	{
		for (int i = 0; i < TERRAIN_GRID - 1; i++)
		{
			const unsigned int a = j * TERRAIN_GRID + i; //row * width + column stores specific indicies 

			const unsigned int b = a + TERRAIN_GRID;   // one row on
			indices.push_back(a);
			indices.push_back(b);
			indices.push_back(a + 1);
			indices.push_back(a + 1);
			indices.push_back(b);
			indices.push_back(b + 1);
		}
	}
	terrainMesh->init(vertices.data(), (unsigned int)vertices.size(), indices.data(), (unsigned
		int)indices.size());
}

void MainGame::initSceneTarget()
{
	//same as initTerrain

	glCreateVertexArrays(1, &emptyVAO);
}

void MainGame::initLightData() {

	const int maxLights = MAX_LIGHTS;

	glCreateBuffers(1, &lightSSBO);
	glNamedBufferStorage(lightSSBO, maxLights * sizeof(Light), nullptr, GL_DYNAMIC_STORAGE_BIT);
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, lightSSBO);

	lights.resize(maxLights);

	std::vector<Light> readback(sunlightCount);
	glGetNamedBufferSubData(lightSSBO, 0, sunlightCount * sizeof(Light), readback.data());

	for (int i = 0; i < sunlightCount; i++) 
	{
		if (memcmp(&readback[i], &lights[i], sizeof(Light)) != 0);
	}

	frameStart = SDL_GetPerformanceCounter();

}

static float nextRandom01(unsigned int& state)
{
	state = state * 1664525u + 1013904223u;
	return (float)(state >> 8) / 16777216.0f;     // 0 up to just under 1
}
static float nextVelocityComponent(unsigned int& state)
{
	float speed = 2.0f + 4.0f * nextRandom01(state);
	if (nextRandom01(state) < 0.5f)
		speed = -speed;
	return speed;
}


void MainGame::LayoutGrid()
{
	positions.resize(MAX_OBJECT_COUNT);
	velocities.resize(MAX_OBJECT_COUNT);
	transforms.resize(MAX_OBJECT_COUNT);

	const bool scatterHeight = (mode != DrawMode::CPU_UPDATE);
	const int side = (int)ceilf(sqrtf((float)objectCount));
	unsigned int randomState = 12345u;
	for (int i = 0; i < objectCount; i++)
	{
		//int x = i % side - side / 2;
		//int z = i / side - side / 2;

		float offset = float(i) * 5;
		
		float randomY = 100.0f + nextRandom01(randomState) * 150.0f; //random starting positions to make scene look more natural 
		float randomZ = -250.0f + nextRandom01(randomState) * 200.0f;
		float randomX = -100.0f + nextRandom01(randomState) * 100.0f;

		glm::vec4 startingPos = glm::vec4(randomX + offset, randomY, randomZ - offset, 0.0f);

		positions[i] = startingPos;//set starting positions for shooting stars (top left of screen)

		velocities[i] = glm::vec4(00.0f, -STAR_SPEED, STAR_SPEED,0.0f);

		float vx = nextVelocityComponent(randomState);
		float vy = nextVelocityComponent(randomState);
		float vz = nextVelocityComponent(randomState);

		velocities[i] += glm::vec4(vx, vy, vz, 0.0f);

	}
	// The ONLY upload of positions and velocities. After this the compute shader owns them.
	glNamedBufferSubData(positionSSBO, 0, objectCount * sizeof(glm::vec4), positions.data());
	glNamedBufferSubData(velocitySSBO, 0, objectCount * sizeof(glm::vec4), velocities.data());
}
void MainGame::linkADS(const GameObject& obj) //LINK SHADERS???
{

	glm::vec3 lightPos(10.0f, 10.0f, -10.0f);
	glm::vec3 lightColor(1.0, 0.929, 0.141);
	glm::vec3 objectColor(1.0f, 1.0f, 1.0f);

	glm::mat4 modelMatrix = obj.transform.GetModel();
	obj.shader->setMat4("model", modelMatrix);

	obj.shader->setVec3("lightPos", lightPos);
	obj.shader->setVec3("lightColor", lightColor);
	obj.shader->setVec3("objectColor", objectColor);

}

void MainGame::linkGeo(const GameObject& obj) {

	obj.shader->setFloat("time", counter);
	obj.shader->setInt("obj_texture", 0);
	obj.shader->setFloat("randColourX", 0.0f);
	obj.shader->setFloat("randColourY", 0.0f);
	obj.shader->setFloat("randColourZ", 0.0f);

}

void MainGame::linkEMapping(const GameObject& obj) {

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_CUBE_MAP,fboSkybox.GetTextureID());

	glm::mat4 modelMatrix = obj.transform.GetModel();
	obj.shader->setMat4("model", modelMatrix);
	obj.shader->setVec3("camPos", fboCamera1.getPos());
	obj.shader->setInt("skyBox", 0);
	obj.shader->setInt("texture2DMap", 1);

}

void MainGame::setPlanetParametersDynamic(const GameObject& obj) {

	lavaTexture->Bind(0);
	noiseTexture->Bind(1);

	glm::mat4 modelMatrix = obj.transform.GetModel();
	planetData.sunPosition = *sun.transform.GetPos();
	planetData.model = modelMatrix;
	planetData.camPos = myCamera.getPos();
	planetData.time = counter / 10.0f;
	planetShader.GetShaderData(planetData);


}

void MainGame::setPlanetParametersStatic(const GameObject& obj)
{

	planetData.planetColor = glm::vec3(1.00, 0.75f, 0.30f);
	planetData.rimLightIntensity = 8.4;
	planetData.rimThickness = 2.0;
	planetData.fogDensity = 1.3f;
	planetData.fogColor = glm::vec3(0.2f, 0.0f, 0.4f);
	planetData.maxDist = 150.0f;
	planetData.minDist = 0.0f;
	planetData.lightStrength = 4;

	planetShader.setInt("lavaTexture", 0);
	planetShader.setInt("noiseTexture", 1);

	planetShader.GetShaderData(planetData);
}
void MainGame::setStarMoveParametersStatic()
{
	starMoveData.time = counter;
	starMoveData.dt = deltaSeconds;
	starMoveData.objectCount = objectCount;

	starMove.GetShaderData(starMoveData);
}


void MainGame::setStarMoveParametersDynamic() 
{
	starMoveData.time = counter;
	starMoveData.dt = deltaSeconds;
	starMoveData.objectCount = objectCount;
	
	starMove.GetShaderData(starMoveData);

}
void MainGame::setBloomParametersDynamic() {

	bloomData.screenTexture = sceneFBO.GetColourTexture();
	bloomData.bloomTexture = sceneFBO.GetBloomTexture();

	bloomComputeShader.GetShaderData(bloomData);
}

void MainGame::setBloomParametersStatic() {

	bloomData.blurRadius = 8.0f;
	bloomData.bloomStrength = 5.0f;
	bloomData.threshold = 0.9f;
}

void MainGame::setObjectParametersDynamic(const GameObject& obj) //object shader 
{
	moonTexture->Bind(0);
	glm::mat4 modelMatrix = obj.transform.GetModel();

	objectData.model = modelMatrix;

	objectShader.GetShaderData(objectData);
}
void MainGame::setObjectParametersStatic(const GameObject& obj) 
{
	objectShader.setInt("diffuse", 0);
	objectData.lightStrength = 4.0f;
	objectShader.GetShaderData(objectData);

}
void MainGame::setGeoParametersDynamic(const GameObject& obj) //DEFERRED RENDER SCENE GEO UNIFROM LINKING
{
	lavaTexture->Bind(0);
	noiseTexture->Bind(1);
	moonTexture->Bind(2);

	glm::mat4 modelMatrix = obj.transform.GetModel();


	if (obj.shader == &geoPassShader)
	{
		geoData.model = modelMatrix;

		geoPassShader.GetShaderData(geoData);
	}


	//PlanetGeoShader ->
	if (obj.shader == &planetGeoPass)
	{
		planetGeoPassData.model = modelMatrix;
		planetGeoPassData.camPos = myCamera.getPos();
		planetGeoPassData.time = counter / 10.0f;

		planetGeoPass.GetShaderData(planetGeoPassData);
	}
	//Sun Geo Pass -> 
	if (obj.shader == &sunGeoPass)
	{
		sunGeoPassData.model = modelMatrix;
		sunGeoPass.GetShaderData(sunGeoPassData);
	}

	//Star Geo Pass->
	if (obj.shader == &starGeoPass)
	{
		starGeoPassData.model = modelMatrix;
		starGeoPass.GetShaderData(starGeoPassData);
	}
		





	
}
void MainGame::setGeoParametersStatic()
{
	//Default Geo Pass->

	geoPassShader.setInt("diffuse", 0);
	geoPassShader.GetShaderData(geoData);

	//Planet Geometry Pass  ->

	planetGeoPass.setInt("lavaTexture", 0);
	planetGeoPass.setInt("noiseTexture", 1);

	planetGeoPassData.fogColor = glm::vec3(0.2f, 0.0f, 0.4f);
	planetGeoPassData.maxDist = 85.0f;
	planetGeoPassData.minDist = 0.0f;

	planetGeoPass.GetShaderData(planetGeoPassData);

	//Sun Geo Pass ->

	sunGeoPass.setInt("sunTexture", 0);
	sunGeoPassData.glowIntensity = 5.0f;

	sunGeoPass.GetShaderData(sunGeoPassData);

	//Star Geo Pass ->

	starGeoPass.setInt("sunTexture", 0);
	starGeoPassData.glowIntensity = 100.0f;

	starGeoPass.GetShaderData(starGeoPassData);

}

void MainGame::setDeferredLightParametersDynamic() //CURRENTLY NOT DOING ANYTHING - DELETE BEFORE SUBMITTING
{
	
	deferredLightPassData.hugePlanetPos = *hugePlanet.transform.GetPos();
	deferredLightPassData.atmosphereColor = atmosphereColors[colorCounter]; //choose the current vec3 
	deferredLightPass.GetShaderData(deferredLightPassData);
}

void MainGame::setDeferredLightParametersStatic()
{
	
	deferredLightPass.setInt("gPosition", 0);
	deferredLightPass.setInt("gNormal", 1);
	deferredLightPass.setInt("gAlbedoSpec", 2);
	deferredLightPass.setInt("gEmission", 3);
	deferredLightPass.setInt("gDepth", 4);

	deferredLightPass.setInt("skyBox", 5);
	sunlightCount = 1;
	deferredLightPassData.lightCount = sunlightCount;
	deferredLightPassData.starLightCount = objectCount / 1.5; //dont need every light lighting
	deferredLightPassData.ambient = 0.05f;
	deferredLightPassData.shininess = 32.0f;
	deferredLightPassData.specularStrength = 0.25f;
	deferredLightPassData.rimLightIntensity = 8.4;
	deferredLightPassData.rimThickness = 7.0;

	

	deferredLightPass.GetShaderData(deferredLightPassData);

}



void MainGame::linkSun(const GameObject& obj) {

	//obj.shader->setBool("nameofBool", sunMoonCheck());

	glm::vec3 sunPos = *sun.transform.GetPos();
	glm::vec3 objectColor(1.0f, 1.0f, 1.0f);

	glm::mat4 modelMatrix = obj.transform.GetModel();
	obj.shader->setMat4("model", modelMatrix);

	obj.shader->setVec3("sunPos", sunPos);
	obj.shader->setVec3("lightColor", sunLightColor);
	obj.shader->setVec3("objectColor", objectColor);

	obj.shader->setInt("sunTexture", 0);

	obj.shader->setFloat("ambientStrength", 4.0f); //Sun brightness
}
void MainGame::linkLighting(const GameObject& obj)
{
	obj.shader->setMat4("model", transform.GetModel());
	obj.shader->setInt("lightCount", sunlightCount);

	lavaTexture->Bind(0); //overwrites initGameObject
	obj.shader->setInt("diffuse", 0);

	//const char* names[] = { "lights[0].position", "lights[0].radius", "lights[0].colour", "lights[0].intensity" };
	//GLuint prog = lightShader->ID();
	//for (int i = 0; i < lightCount; i++)
	//{
	//	GLuint idx = glGetProgramResourceIndex(prog, GL_BUFFER_VARIABLE, names[i]);
	//	GLint offset = -1;
	//	GLenum prop = GL_OFFSET;
	//	glGetProgramResourceiv(prog, GL_BUFFER_VARIABLE, idx, 1, &prop, 1, nullptr, &offset);
	//std::cout << names[i] << " gpu offset " << offset << std::endl;
	//}


}

void MainGame::DrawObjects(const GameObject& obj, const Camera& camera) {

	obj.shader->Bind();
	
	if (obj.shader != lightShader) {
		obj.shader->Update(obj.transform, camera);
	}
	

	if (obj.shader == ADS) {
		linkADS(obj);
	}

	if (obj.shader == eMapShader) 
	{
		linkEMapping(obj);
	}

	if (obj.shader == geoShader) {
		linkGeo(obj);
	
	}

	if (obj.shader == &planetShader) {

		setPlanetParametersDynamic(obj);
		
	}

	if (obj.shader == &objectShader) {
		setObjectParametersDynamic(obj);
	}

	if (obj.shader == lightShader) {
		linkLighting(obj);
	}

	if (obj.shader == sunShader) {
		linkSun(obj);
	}

	if (obj.shader != eMapShader) {

		if (obj.diffuse) {
			obj.diffuse->Bind(0);
		}

		if (obj.normalMap) {
			obj.normalMap->Bind(1);
		}
	}
	
	
	obj.mesh->draw();
}

void MainGame::drawGame()
{
	//sceneFBO.BindFBO();
	
	_gameDisplay->clearDisplay(0.0f, 0.0f, 0.0f, 1.0f);

	Uint64 t0 = SDL_GetPerformanceCounter();

	GetCameraData();
	objTransform();
	GetLightData();

	BeginTimer(computeTimer);

	switch (mode) {

	//case DrawMode::CPU_UPDATE: objTransform();  break;
	//case DrawMode::COMPUTE_MOVE: DispatchMove(); break;
	//case DrawMode::COMPUTE_BLOOM: DispatchBloom(); break;
		
	}
	if (terrainOn)
		DispatchTerrain();

	EndTimer();

	updateMsTotal += msSince(t0);
	BeginTimer(drawTimer);

	Uint64 submitStart = SDL_GetPerformanceCounter();


	if (msaaOn)
	{
		msaaFBO.BindFBO();
	}
	else
	{
		sceneFBO.BindFBO();
	}


	if(terrainOn)	
	DrawTerrain();



	if (gBufferOn) {
	
		RenderDeferredScene();
	}
	else
	{
		glViewport(0, 0, _gameDisplay->getWidth(), _gameDisplay->getHeight()); //non FBO scene
		skybox.draw(&myCamera); //draw skybox
		
		if(planet.shader != &planetShader)
		planet.shader = &planetShader; //set shaders back to the forward rendered shader equivelants

		if (planet.shader != sunShader)
		sun.shader = sunShader;
	
		DrawObjects(planet, myCamera);
		DrawObjects(sun, myCamera);

		glClear(GL_DEPTH_BUFFER_BIT); //clear so theres no interference
		//FBO DRAWS GO HERE
		glViewport(0, _gameDisplay->getHeight() - 800, 300, 250);//FBO screen

		fboSkybox.draw(&fboCamera1); //draw fbo skybox
		DrawObjects(eMapMonkey, fboCamera1); //draw fbo monkey

		glViewport(0, _gameDisplay->getHeight() - 200, 300, 250);//FBO screen

		fboSkybox.draw(&fboCamera2); //draw fbo skybox
		DrawObjects(explodingMonkey, fboCamera2); //draw fbo monkey

		glViewport(0, 0, _gameDisplay->getWidth(), _gameDisplay->getHeight()); //restore view port
	}
	

	if (msaaOn) //press M
	{
		msaaFBO.UnbindFBO();
		glBlitNamedFramebuffer(msaaFBO.GetFrameBuffer(), sceneFBO.GetFrameBuffer(), 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, GL_COLOR_BUFFER_BIT, GL_NEAREST);
		
	}
	else {
		sceneFBO.UnbindFBO();
	}


	switch (switchMode) //Decides which effect is currently displaying
	{
	case FinalPass::BLOOM: DrawBloom(); break;
	case FinalPass::ADVEFFECTS: DrawAdvancedEffects(); break;
	case FinalPass::EFFECTS: DrawScreenEffects(); break;
	}
	

	Uint64 t1 = SDL_GetPerformanceCounter();

	if (mode == DrawMode::CPU_UPDATE)
		UploadTransforms();
	
	submitMsTotal += msSince(t1);
	EndTimer();

	computeMsTotal += ReadTimer(computeTimer);  
	drawMsTotal += ReadTimer(drawTimer);

	_gameDisplay->swapBuffer();
	frameIndex++;
	recordFrameTime();
} 

void MainGame::DrawTerrain() {
	glBindTextureUnit(HEIGHT_TEXTURE_UNIT, heightTexture);
	drawTerrainShader->Bind();
	drawTerrainShader->setInt("heightMap", HEIGHT_TEXTURE_UNIT);
	terrainMesh->draw();
}


void MainGame::DrawAdvancedEffects()
{

	glBindFramebuffer(GL_FRAMEBUFFER, 0);   // the window
	glDisable(GL_DEPTH_TEST);               // one flat triangle has nothing to be in front of

	Shader* shader = RenderShaders[renderCounter];

	shader->Bind();

	if (shader == toneMapShader)
	{
		glBindTextureUnit(0, sceneFBO.GetColourTexture());   // 0, "binding = 0" in tonemap.frag
		glUniform1f(exposureLoc, toneMapExposure);
	}

	glBindVertexArray(sceneFBO.quadVAO);
	glBindTexture(GL_TEXTURE_2D, sceneFBO.GetColourTexture());

	//glBindVertexArray(emptyVAO);

	glDrawArrays(GL_TRIANGLES, 0, 6);
	glEnable(GL_DEPTH_TEST);
}

void MainGame::RenderDeferredScene()
{
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER,3,positionSSBO); //bind positionSSBO 
	DispatchStars();
	DeferredGeometryPass(); //geometry pass
	DeferredLightPass(); //lighting pass
	
}


void MainGame::DeferredGeometryPass() //PASS THROUGH  SPECIFIC SHADER
{
	// Render scenes geometry data into gbuffer
	GBuffer.BindGbuffer();
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//Render objects in scene to gBuffer 
	DrawInstanced(shootingStars);

	if(planet.shader != &planetGeoPass)
	planet.shader = &planetGeoPass;
	DrawDeferredObject(planet, planetGeoPass);

	if (hugePlanet.shader != &geoPassShader)
	hugePlanet.shader = &geoPassShader;
	DrawDeferredObject(hugePlanet, geoPassShader);

	if (sun.shader != &sunGeoPass)
	sun.shader = &sunGeoPass;
	DrawDeferredObject(sun, sunGeoPass);

	if (otherPlanet.shader != &geoPassShader)
		otherPlanet.shader = &geoPassShader;
	DrawDeferredObject(otherPlanet, geoPassShader);

	GBuffer.UnbindGbuffer();
}

void MainGame::DrawDeferredObject(const GameObject& obj, Shader& shader)
{
	shader.Bind();

	setGeoParametersDynamic(obj);
	obj.mesh->draw();

}

void MainGame::DeferredLightPass()
{
	const GLuint outputFramebuffer = msaaOn ? msaaFBO.GetFrameBuffer() : sceneFBO.GetFrameBuffer(); //output no matter which fbo is enabled
	glBindFramebuffer(GL_FRAMEBUFFER, outputFramebuffer);
	glDisable(GL_DEPTH_TEST);

	deferredLightPass.Bind();

	//bind all data

	glActiveTexture(GL_TEXTURE0); 
	glBindTexture(GL_TEXTURE_2D, GBuffer.gPosition);
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, GBuffer.gNormal);
	glActiveTexture(GL_TEXTURE2);
	glBindTexture(GL_TEXTURE_2D, GBuffer.gAlbedoSpec);
	glActiveTexture(GL_TEXTURE3);
	glBindTexture(GL_TEXTURE_2D, GBuffer.gEmission);
	glActiveTexture(GL_TEXTURE4);
	glBindTexture(GL_TEXTURE_2D, GBuffer.gDepth);
	glActiveTexture(GL_TEXTURE5);
	glBindTexture(GL_TEXTURE_CUBE_MAP, skybox.GetTextureID());

	setDeferredLightParametersDynamic();

	glBindVertexArray(sceneFBO.quadVAO);
	glDrawArrays(GL_TRIANGLES, 0, 6);
	glEnable(GL_DEPTH_TEST);

	
}

void MainGame::DrawBloom()
{
	DispatchBloom();

	glBindFramebuffer(GL_FRAMEBUFFER, 0);   // the window
	glDisable(GL_DEPTH_TEST);               // one flat triangle has nothing to be in front of

	bloomCombineShader->Bind();
	bloomCombineShader->setInt("screenTexture", 0); //link screen  = 0
	bloomCombineShader->setInt("bloomTexture", 1); //link bloom  = 1
	bloomCombineShader->setBool("isBloomEnabled", bloomOn);

	glActiveTexture(GL_TEXTURE0);
	glBindVertexArray(sceneFBO.quadVAO);
	glBindTexture(GL_TEXTURE_2D, sceneFBO.GetColourTexture());

	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, sceneFBO.GetBloomTexture()); //add bloom mask on top w/ bloomCombine.frag

	glDrawArrays(GL_TRIANGLES, 0, 6);
	glEnable(GL_DEPTH_TEST);


}

void MainGame::DrawScreenEffects() {

	glBindFramebuffer(GL_FRAMEBUFFER, 0);   // the window
	glDisable(GL_DEPTH_TEST); 
	
	FBOShaders[FBOshaderCounter]->Bind();
	FBOShaders[FBOshaderCounter]->setFloat("time", counter); //Linked screen shake

	glBindVertexArray(sceneFBO.quadVAO);
	glBindTexture(GL_TEXTURE_2D, sceneFBO.GetColourTexture());

	glDrawArrays(GL_TRIANGLES, 0, 6);
	glEnable(GL_DEPTH_TEST);
}

void MainGame::RenderFBO() {

	glDisable(GL_DEPTH_TEST);
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f); //quad white
	glClear(GL_COLOR_BUFFER_BIT);

	FBOShaders[FBOshaderCounter]->Bind();
	FBOShaders[FBOshaderCounter]->setFloat("time", counter); //Linked screen shake

	bloomCombineShader->Bind();
	bloomCombineShader->setInt("screenTexture", 0); //link screen  = 0
	bloomCombineShader->setInt("bloomTexture", 1); //link bloom  = 1
	bloomCombineShader->setBool("isBloomEnabled", bloomOn);

	glBindVertexArray(sceneFBO.quadVAO);
	glBindTexture(GL_TEXTURE_2D, sceneFBO.GetColourTexture());

	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, sceneFBO.GetBloomTexture()); //add bloom mask on top w/ bloomCombine.frag

	glDrawArrays(GL_TRIANGLES, 0, 6);

}
void MainGame::BeginTimer(GLuint* queries)
{
	glBeginQuery(GL_TIME_ELAPSED, queries[frameIndex & 1]);
}

void MainGame::EndTimer()
{
	glEndQuery(GL_TIME_ELAPSED);
}

double MainGame::ReadTimer(GLuint* queries)
{
	if (frameIndex == 0)
		return 0.0;
	GLuint64 ns = 0;
	glGetQueryObjectui64v(queries[(frameIndex + 1) & 1], GL_QUERY_RESULT, &ns);
	return ns / 1.0e6;
}


void MainGame::DrawInstanced(const GameObject& obj) 
{
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 2, modelSSBO);
	obj.shader->Bind();
	obj.mesh->drawInstanced(objectCount);

}

void MainGame::DispatchStars()
{
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, POSITION_BINDING, positionSSBO);   // read 

	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, VELOCITY_BINDING, velocitySSBO);   // read 

	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, MODEL_BINDING, modelSSBO);         // written 	// The grid is side objects wide at 2 units each, centred on the origin, so the walls are at +-side.

	starMove.Bind();
	setStarMoveParametersDynamic();

	const GLuint groups = (GLuint)((objectCount + LOCAL_SIZE - 1) / LOCAL_SIZE);

	glDispatchCompute(groups, 1, 1); // The draw reads what the dispatch wrote. Without this it may read old data.
	glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);
}

void MainGame::DispatchMove() //GPU compute shader to move objects
{
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, POSITION_BINDING, positionSSBO);   // read 

	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, VELOCITY_BINDING, velocitySSBO);   // read 

	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, MODEL_BINDING, modelSSBO);         // written 	// The grid is side objects wide at 2 units each, centred on the origin, so the walls are at +-side.

	const int side = (int)ceilf(sqrtf((float)objectCount));
	const float halfSide = (float)side;
	moveShader->Bind();

	glUniform1f(moveTimeLoc, counter);
	glUniform1f(moveDtLoc, deltaSeconds);
	glUniform1ui(moveCountLoc, (GLuint)objectCount);
	glUniform1f(moveHalfSideLoc, halfSide);
	glUniform1f(moveBoxHeightLoc, BOX_HEIGHT);

	// Round up: 10,000 / 64 is 156.25, so 157 workgroups. The shader's guard skips the extra invocations.

	const GLuint groups = (GLuint)((objectCount + LOCAL_SIZE - 1) / LOCAL_SIZE);

	glDispatchCompute(groups, 1, 1); // The draw reads what the dispatch wrote. Without this it may read old data.
	glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);
}

void MainGame::DispatchBloom()//GPU compute shader to move objects
{
	bloomOn = true;

	glBindImageTexture(0, bloomData.screenTexture, 0, GL_FALSE, 0, GL_READ_ONLY, GL_RGBA16F); // read scene texture
	glBindImageTexture(1, bloomData.bloomTexture, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_RGBA16F); //write scene w/ bloom
	bloomComputeShader.Bind();
	setBloomParametersDynamic();
	bloomComputeShader.GetShaderData(bloomData);



	const GLuint groupsX = (_gameDisplay->getWidth() + 15) / 16;
	const GLuint groupsY = (_gameDisplay->getHeight() + 15) / 16;

	glDispatchCompute(groupsX, groupsY, 1); // The draw reads what the dispatch wrote. Without this it may read old data.
	glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT | GL_TEXTURE_FETCH_BARRIER_BIT);


}

void MainGame::DispatchTerrain()
{
	glBindImageTexture(HEIGHT_IMAGE_UNIT, heightTexture, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_R32F);

	terrainShader->Bind();
	glUniform1f(terrainTimeLoc, counter);

	const GLuint groups = (GLuint)((TERRAIN_TEXTURE_SIZE + (IMAGE_LOCAL_SIZE - 1)) / IMAGE_LOCAL_SIZE);

	glDispatchCompute(groups, groups, 1);
	glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT | GL_TEXTURE_FETCH_BARRIER_BIT);
}

void MainGame::GetCameraData() {
	CameraData camData;

	camData.view = myCamera.getView();
	camData.projection = myCamera.getProjection();
	camData.pos = myCamera.getPos();

	glNamedBufferSubData(cameraUBO, 0, sizeof(camData), &camData);
}

void MainGame::GetLightData() 
{

	for (int i = 0; i < sunlightCount; i++) //The shooting star lights are done through the positionSSBO on the GPU
	{
		float two_pi = TWO_PI;
		float radius = 100.0f;
		glm::vec3 sunPos = *sun.transform.GetPos();
		float angle = i * two_pi / sunlightCount + counter;
		
		lights[i].pos = sunPos; //spawn lights on sun    
		lights[i].radius = radius;
		lights[i].color = sunLightColor;                              
		lights[i].intensity = 3.0f / sunlightCount;
	}
	glNamedBufferSubData(lightSSBO, 0, sunlightCount * sizeof(Light), lights.data());
}

void MainGame::KeyInput() {

	FineTuneVariables();

	const Uint8* state = SDL_GetKeyboardState(NULL);
	bool tabPressed = state[SDL_SCANCODE_TAB];
	bool returnPressed = state[SDL_SCANCODE_RETURN];

	if (tabPressed && !previousFBOState) {

		ChangeFBOShader();
	}
	previousFBOState = tabPressed;

	if (returnPressed && !previousRenderState) {
		ChangeRenderShader();

	}
	previousRenderState = returnPressed;

}

void MainGame::ChangeAtmosphereColor() //Changes colour of rim lighting 
{
	colorCounter++;
	if (colorCounter >= atmosphereColors.size()) {
		colorCounter = 0;
	}
}
void MainGame::ChangeFBOShader() { //Change FBO

	FBOshaderCounter++; 
	if (FBOshaderCounter >= FBOShaders.size()) {

		FBOshaderCounter = 0; 
	}
}

void MainGame::ChangeRenderShader() { //Currently only '1 RenderShader' but here if in the future there are
	renderCounter++;

	if (renderCounter >= RenderShaders.size()) {
		renderCounter = 0;
	}
}

void MainGame::FineTuneVariables() {

	const Uint8* state = SDL_GetKeyboardState(NULL);

	if (state[SDL_SCANCODE_W]) sunPos -= sunPosXchanger; //forward

	if (state[SDL_SCANCODE_S])  sunPos += sunPosXchanger; //back

	if (state[SDL_SCANCODE_E]) sunPos += sunPosYchanger; //up
	
	if(state[SDL_SCANCODE_Q])  sunPos -= sunPosYchanger; //down

	if (state[SDL_SCANCODE_D])  sunPos -= sunPosZchanger; //right

	if (state[SDL_SCANCODE_A])  sunPos += sunPosZchanger; //left

	//if (state[SDL_SCANCODE_UP]) deferredLightPassData.rimLightIntensity += 0.05f;

	//if (state[SDL_SCANCODE_DOWN]) deferredLightPassData.rimLightIntensity -= 0.05f;

	//if (state[SDL_SCANCODE_LEFT]) deferredLightPassData.rimThickness += 0.05f;

	//if (state[SDL_SCANCODE_RIGHT]) deferredLightPassData.rimThickness -= 0.05f;

	planetData.rimLightIntensity = glm::clamp(planetData.rimLightIntensity, 0.0f, 50.0f);
	planetData.rimThickness = glm::clamp(planetData.rimThickness, 0.0f, 50.0f);

	sun.transform.SetPos(sunPos);

}


//--------------------------------------------------------UNUSED LAB CODE ---------------------------------------------------------------------------------------- Kept in for proof of work



void MainGame::UploadTransforms() {
	glNamedBufferSubData(modelSSBO, 0, objectCount * sizeof(glm::mat4), transforms.data());
}

void MainGame::recordFrameTime()
{
	Uint64 now = SDL_GetPerformanceCounter();
	if (frameStart != 0)
	{
		double frameMs = (now - frameStart) * 1000.0 / SDL_GetPerformanceFrequency();
		deltaSeconds = (float)(frameMs / 1000.0);   // dt for move.comp next frame
		counter += deltaSeconds;
		frameMsTotal += frameMs;
	}
	frameStart = now;
	framesTimed++;
	if (framesTimed == 60)
	{
		//static const char* names[] = { "", "cpu update", "compute move" };
		//std::cout << names[(int)mode] << "  " << objectCount << " objects"
		//	<< "  update " << updateMsTotal / framesTimed << " ms"
		//	<< "  submit " << submitMsTotal / framesTimed << " ms"
		//	<< "  compute " << computeMsTotal / framesTimed << " ms"
		//	<< "  draw " << drawMsTotal / framesTimed << " ms"
		//	<< "  frame " << frameMsTotal / framesTimed << " ms" << std::endl;
		//updateMsTotal = submitMsTotal = computeMsTotal = drawMsTotal = frameMsTotal = 0.0;
		//framesTimed = 0;
	}
}

void MainGame::UpdateCounter() {

	Uint64 now = SDL_GetPerformanceCounter();
	double frameMs = (now - frameStart) * 1000.0 / SDL_GetPerformanceFrequency();
	frameStart = now;

	counter += (float)(frameMs / 1000.0); //60fps


}
