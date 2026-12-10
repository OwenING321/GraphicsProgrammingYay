#include "MainGame.h"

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

	//small Planet
	smallPlanet.mesh = new Mesh();
	smallPlanet.mesh->loadModel("..\\res\\ball.obj");
	smallPlanet.shader = &geoPassShader;
	smallPlanet.diffuse = moonTexture;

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

void MainGame::initCameraData() {

	glCreateBuffers(1, &cameraUBO);
	glNamedBufferStorage(cameraUBO, sizeof(CameraData), nullptr, GL_DYNAMIC_STORAGE_BIT); //GL_DYNAMIC_STORAGE_BIT allows easy creation later
	glBindBufferBase(GL_UNIFORM_BUFFER, 0, cameraUBO);

}

void MainGame::initCameras()
{
	myCamera.initCamera(glm::vec3(90, -10, 0), 70.0f, (float)_gameDisplay->getWidth() / _gameDisplay->getHeight(), 0.01f, 1000.0f);
	myCamera.setLook(glm::vec3(0.0f, 0.0f, 0.0f));

	fboCamera1.initCamera(glm::vec3(0, 0, 10), 70.0f, (float)_gameDisplay->getWidth() / _gameDisplay->getHeight(), 0.01f, 1000.0f);
	fboCamera1.setLook(glm::vec3(0.0f, 0.0f, 0.0f));

	fboCamera2.initCamera(glm::vec3(0, 0, -10), 70.0f, (float)_gameDisplay->getWidth() / _gameDisplay->getHeight(), 0.01f, 1000.0f);
	fboCamera2.setLook(glm::vec3(0.0f, 0.0f, 0.0f));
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
void MainGame::initSceneTarget()
{
	//same as initTerrain

	glCreateVertexArrays(1, &emptyVAO);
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
}
