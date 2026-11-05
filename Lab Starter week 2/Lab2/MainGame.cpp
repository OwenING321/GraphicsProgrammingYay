#include "MainGame.h"
#include "Camera.h"
#include <iostream>
#include <string>
#include <cmath>

static const int MAX_OBJECT_COUNT = 10;

MainGame::MainGame()
{
	_gameState = GameState::PLAY;
	_gameDisplay = new Display(); //new display


	//turn below into struct? 
	mode = 2;
	objectCount = 10;
	frameIndex = 0;
	frameStart = 0;
}

MainGame::~MainGame()
{
	delete ADS;
	delete geoShader;
	delete FBOShader;
	delete eMapShader;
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

	while (SDL_PollEvent(&evnt)) //get and process events
	{
		switch (evnt.type)
		{
		case SDL_QUIT:
			_gameState = GameState::EXIT;
			break;

		case SDL_MOUSEMOTION:
			float sensitivity = 0.002f;
			myCamera.RotateY(-evnt.motion.xrel * sensitivity);
			myCamera.Pitch(evnt.motion.yrel * sensitivity);
			break;
		}
	}
}

void MainGame::initSystems()
{
	_gameDisplay->initDisplay(); 

	fbo.GenerateFBO();
	fbo.initQuads();
	initTextures();
	initShaders();
	initObjects();
	

	//CACHE SHADERS 

	glCreateBuffers(1, &modelSSBO);
	glNamedBufferStorage(modelSSBO, MAX_OBJECT_COUNT * sizeof(glm::mat4), nullptr, GL_DYNAMIC_STORAGE_BIT);

	modelLocation = glGetUniformLocation(objectShader->ID(), "model");
	
	planetShader.LinkUniforms();

	/* FOR COURSEWORK --->*/  myCamera.initCamera(glm::vec3(0, 5, 0), 70.0f, (float)_gameDisplay->getWidth()/_gameDisplay->getHeight(), 0.01f, 1000.0f);
	/*  LAB --->  myCamera.initCamera(glm::vec3(0.0f, 70.0f, -150.0f), 70.0f, (float)_gameDisplay->getWidth() / _gameDisplay->getHeight(), 0.1f, 2000.0f);*/
	//myCamera.setLook(glm::vec3(0.0f, 0.0f, 0.0f));

	fboCamera.initCamera(glm::vec3(0, 30, 10), 70.0f, (float)_gameDisplay->getWidth() / _gameDisplay->getHeight(), 0.01f, 1000.0f);
	fboCamera.Pitch(90.0f);
	LayoutGrid();

	glCreateQueries(GL_TIME_ELAPSED, 2, gpuTimer);    // once

	initCameraData();
	initLightData();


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


	
	vector<std::string> faces
	{
		"..\\res\\skybox\\right.jpg",
		"..\\res\\skybox\\left.jpg",
		"..\\res\\skybox\\top.jpg",
		"..\\res\\skybox\\bottom.jpg",
		"..\\res\\skybox\\front.jpg",
		"..\\res\\skybox\\back.jpg"
	};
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

	objectShader = new Shader();
	objectShader->init("..\\res\\object.vert", "..\\res\\object.frag");

	instancedShader = new Shader();
	instancedShader->init("..\\res\\instanced.vert", "..\\res\\object.frag");

	planetShader.init("..\\res\\noiseShader.vert","..\\res\\noiseShader.frag");

	//obj shaders
	shaders.push_back(ADS);
	shaders.push_back(geoShader);
	shaders.push_back(eMapShader);
	shaders.push_back(noiseShader);
	shaders.push_back(lightShader);
	shaders.push_back(sunShader);
	shaders.push_back(objectShader);
	shaders.push_back(instancedShader);
	

	//FBO shaders
	FBOShaders.push_back(FBOShader);
	FBOShaders.push_back(FBOgreyScaleShader);
	FBOShaders.push_back(FBOinversionShader);
	FBOShaders.push_back(FBOshakeShader);
	FBOShaders.push_back(FBOsharpenShader);
	FBOShaders.push_back(FBOglowShader);
}

void MainGame::initObjects() {

	//monkey.mesh = new Mesh(); 
	//monkey.mesh->loadModel("..\\res\\monkey3.obj");
	//monkey.shader = lightShader;//overwritten later - fix
	//monkey.diffuse = lavaTexture; //overwritten later - fix

	//Planet
	planet.mesh = new Mesh();
	planet.mesh->loadModel("..\\res\\ball.obj");
	planet.shader = &planetShader;
	planet.diffuse = lavaTexture;
	
	//Sun

	sun.mesh = new Mesh();
	sun.mesh->loadModel("..\\res\\ball.obj");
	sun.shader = sunShader;
	sun.diffuse = lavaTexture;
	sun.transform.SetPos(sunPos);


	//Lab 8

	thousandBalls.mesh = new Mesh();
	thousandBalls.mesh->loadModel("..\\res\\ball.obj");
	thousandBalls.shader = objectShader;

	InstancedObject.mesh = new Mesh();
	InstancedObject.mesh->loadModel("..\\res\\ball.obj");
	InstancedObject.shader = instancedShader;


	//warp it in a way that if the textures / shaders/ whatever isnt used for an object, delete them. 
}

void MainGame::initCameraData() {

	glCreateBuffers(1, &cameraUBO);
	glNamedBufferStorage(cameraUBO, sizeof(CameraData), nullptr, GL_DYNAMIC_STORAGE_BIT); //GL_DYNAMIC_STORAGE_BIT allows easy creation later
	glBindBufferBase(GL_UNIFORM_BUFFER, 0, cameraUBO);

}

void MainGame::initLightData() {

	const int maxLights = MAX_LIGHTS;

	glCreateBuffers(1, &lightSSBO);
	glNamedBufferStorage(lightSSBO, maxLights * sizeof(Light), nullptr, GL_DYNAMIC_STORAGE_BIT);
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, lightSSBO);

	lights.resize(maxLights);

	std::vector<Light> readback(lightCount);
	glGetNamedBufferSubData(lightSSBO, 0, lightCount * sizeof(Light), readback.data());

	for (int i = 0; i < lightCount; i++) 
	{
		if (memcmp(&readback[i], &lights[i], sizeof(Light)) != 0);
	}

	frameStart = SDL_GetPerformanceCounter();

}

void MainGame::LayoutGrid() {

	positions.resize(MAX_OBJECT_COUNT);
	transforms.resize(MAX_OBJECT_COUNT);
	const int side = (int)ceilf(sqrtf((float)objectCount));
	for (int i = 0; i < objectCount; i++)
	{
		int x = i % side - side / 2;
		int z = i / side - side / 2;
		positions[i] = glm::vec3(x * 2.0f, 0.0f, z * 2.0f);
	}
		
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
	
	glm::mat4 modelMatrix = obj.transform.GetModel();
	obj.shader->setMat4("model", modelMatrix);
	obj.shader->setVec3("camPos", fboCamera.getPos());
	obj.shader->setInt("skyBox", 0);
	obj.shader->setInt("texture2DMap", 1);

}

void MainGame::linkNoise(const GameObject& obj) {

	
	glm::mat4 modelMatrix = obj.transform.GetModel();

	planetData.sunPosition = *sun.transform.GetPos();
	planetData.planetColor = glm::vec3(1.00, 0.75f, 0.30f);
	planetData.model = modelMatrix;
	planetData.camPos = myCamera.getPos();	
	planetData.rimLightIntensity = 8.4;
	planetData.rimThickness = 7.0;
	planetData.time = counter / 10.0f;
	planetData.fogDensity = 1.3f;
	planetData.fogColor = glm::vec3(0.2f, 0.0f, 0.4f);
	planetData.maxDist = 85.0f;
	planetData.minDist = 0.0f;

	planetShader.GetShaderData(planetData);
	


	/*glm::vec3 sunPos = *sun.transform.GetPos();
	glm::vec3 planetColor = glm::vec3(1.00, 0.75f, 0.30f);

	obj.shader->setVec3("sunPos", sunPos);
	obj.shader->setVec3("planetColor", planetColor);
	obj.shader->setVec3("camPos", myCamera.getPos());
	obj.shader->setFloat("rimLightIntensity", planetData.rimLightIntensity);
	obj.shader->setFloat("rimThickness", planetData.rimThickness);
	obj.shader->setFloat("time", counter / 10);
	obj.shader->setFloat("fogDensity", 1.3f);
	obj.shader->setVec3("fogColor", glm::vec3(0.2f, 0.0f, 0.4f));
	obj.shader->setFloat("maxDist", 85.0f);
	obj.shader->setFloat("minDist", 0.0f);
	obj.shader->setInt("lavaTexture", 0); //sampler2D
	obj.shader->setInt("noiseTexture", 1); //sampler2D

	glm::mat4 modelMatrix = obj.transform.GetModel();
	obj.shader->setMat4("model", modelMatrix);

	lavaTexture->Bind(0); //overwrites initGameObject
	noiseTexture->Bind(1); //overwrites initGameObject
	
	*/
}


void MainGame::linkSun(const GameObject& obj) {

	//obj.shader->setBool("nameofBool", sunMoonCheck());

	glm::vec3 sunPos = *sun.transform.GetPos();
	glm::vec3 lightColor(1.0, 0.929, 0.141);
	glm::vec3 objectColor(1.0f, 1.0f, 1.0f);

	glm::mat4 modelMatrix = obj.transform.GetModel();
	obj.shader->setMat4("model", modelMatrix);

	obj.shader->setVec3("sunPos", sunPos);
	obj.shader->setVec3("lightColor", lightColor);
	obj.shader->setVec3("objectColor", objectColor);

	obj.shader->setInt("sunTexture", 0);


	obj.shader->setFloat("ambientStrength", 4.0f); //Sun brightness
}
void MainGame::linkLighting(const GameObject& obj)
{
	obj.shader->setMat4("model", transform.GetModel());
	obj.shader->setInt("lightCount", lightCount);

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

		linkNoise(obj);
		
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
	_gameDisplay->clearDisplay(0.0f, 0.0f, 0.0f, 1.0f);

	Uint64 t0 = SDL_GetPerformanceCounter();

	GetCameraData();
	GetLightData();
	objTransform();

	updateMsTotal += msSince(t0);

	Uint64 submitStart = SDL_GetPerformanceCounter();
	glBeginQuery(GL_TIME_ELAPSED, gpuTimer[frameIndex & 1]);

	           // task 1
	//else           drawInstanced();            // task 2

	fbo.BindFBO();


	skybox.draw(&myCamera); //draw skybox

	glViewport(0, _gameDisplay->getHeight() - 600, 200, 200); //FBO screen
	monkey.shader = geoShader; //overwrites initGameObject

	//FBO DRAWS GO HERE
	//DrawObjects(monkey, fboCamera); //draw fbo monkey
	//skybox.draw(&fboCamera); //draw fbo skybox
	
	glViewport(0, 0, _gameDisplay->getWidth(), _gameDisplay->getHeight()); //non FBO scene

	monkey.shader = lightShader; //overwrites initGameObject
	DrawObjects(planet, myCamera);
	DrawObjects(sun, myCamera); //draw monkey

	//if (mode == 1) DrawPerObject(thousandBalls);
	//if (mode == 2) DrawInstanced(InstancedObject);

	fbo.UnbindFBO();

	RenderFBO();

	glEndQuery(GL_TIME_ELAPSED);

	submitMsTotal += msSince(submitStart);

	if (frameIndex > 0)
	{
		GLuint64 ns = 0;
		glGetQueryObjectui64v(gpuTimer[(frameIndex + 1) & 1], GL_QUERY_RESULT, &ns);
		gpuMsTotal += ns / 1.0e6;
	}


	_gameDisplay->swapBuffer();
	frameIndex++;
	recordFrameTime();
	
} 

void MainGame::DrawPerObject(const GameObject& obj) {

	obj.shader->Bind();
	for (int i = 0; i < objectCount; i++)
	{
		glUniformMatrix4fv(modelLocation, 1, GL_FALSE, &transforms[i][0][0]);

		obj.mesh->draw();
	}

}

void MainGame::DrawInstanced(const GameObject& obj) {

	glNamedBufferSubData(modelSSBO, 0, objectCount * sizeof(glm::mat4), transforms.data());
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 2, modelSSBO);
	instancedShader->Bind();
	obj.mesh->drawInstanced(objectCount);

}
void MainGame::recordFrameTime() {

	Uint64 now = SDL_GetPerformanceCounter();
	if (frameStart != 0)
	{
		double frameMs = (now - frameStart) * 1000.0 / SDL_GetPerformanceFrequency();
		counter += (float)(frameMs / 1000.0);
		frameMsTotal += frameMs;
	}
	frameStart = now;

	framesTimed++;
	if (framesTimed == 60)
	{
		//std::cout << (mode == 1 ? "per-object  " : "instanced  ") << objectCount << " objects"
		//	<< "  update " << updateMsTotal / framesTimed << " ms"
		//	<< "  submit " << submitMsTotal / framesTimed << " ms"
		//	<< "  gpu " << gpuMsTotal / framesTimed << " ms"
		//	<< "  frame " << frameMsTotal / framesTimed << " ms" << std::endl;
		//updateMsTotal = submitMsTotal = gpuMsTotal = frameMsTotal = 0.0;
		framesTimed = 0;
	}


}




bool MainGame::sunMoonCheck() {

	glm::vec3 sunPos = *sun.transform.GetPos();
	glm::vec3 moonPos = *moon.transform.GetPos();
	float acceptedDist = 20.0f;

	float distance = glm::length(sunPos - moonPos);

	if (distance < acceptedDist) return true;

	return false;
}
void MainGame::objTransform() {

//   KEY: changing X value brings object Away(+)/towards(-) based on current camera position
//   KEY: changing Y value moves object up(+)/down(-)
//   KEY: changing Z vaule moves object left(+)/right(-)based on current camera position

	//monkey.transform.SetPos(glm::vec3(0.0, 0.0, 0.0));
	//monkey.transform.SetRot(glm::vec3(0.0, counter * 1, 0.0));
	//monkey.transform.SetScale(glm::vec3(10.0, 10.0, 10.0));

	
	planet.transform.SetPos(glm::vec3(-50.0, 10.0, -10.0));
	planet.transform.SetRot(glm::vec3(0.0, counter * 0.1, 0.0));
	planet.transform.SetScale(glm::vec3(10.0, 10.0, 10.0));

	//sun.transform.SetPos(glm::vec3(-30.0, 20, -15));
	//sun.transform.SetPos(glm::vec3((-75 + counter / 1.5), (-10.0 + counter / 2), -10.0 + counter * 2)); //90, 20, 0
	sun.transform.SetRot(glm::vec3(0.0, counter * 0.1, 0.0));
	sun.transform.SetScale(glm::vec3(5.0, 5.0, 5.0));


	const glm::vec3 up(0.0f, 1.0f, 0.0f);
	const glm::vec3 scale(0.6f);
	for (int i = 0; i < objectCount; i++)
		transforms[i] = glm::translate(positions[i]) * glm::rotate(counter + i * 0.01f, up) * glm::scale(scale);

}



void MainGame::RenderFBO() {

	glDisable(GL_DEPTH_TEST);
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f); //quad white
	glClear(GL_COLOR_BUFFER_BIT);

	FBOShaders[FBOshaderCounter]->Bind(); 
	FBOShaders[FBOshaderCounter]->setFloat("time", counter); //Linked screen shake

	glBindVertexArray(fbo.quadVAO);
	glBindTexture(GL_TEXTURE_2D, fbo.cBO);
	glDrawArrays(GL_TRIANGLES, 0, 6);

}

void MainGame::ChangeFBOShader() {

	FBOshaderCounter++; //when tab is pressed, add to the counter - switch 
	if (FBOshaderCounter >= FBOShaders.size()) {
		
		FBOshaderCounter = 0; //go back to start of list
	}
}

void MainGame::GetCameraData() {

	CameraData camData;

	camData.view = myCamera.getView();
	camData.projection = myCamera.getProjection();
	camData.pos = myCamera.getPos();

	glNamedBufferSubData(cameraUBO, 0, sizeof(camData), &camData);

}

void MainGame::GetLightData() {

	lightCount = 1;

	for (int i = 0; i < lightCount; i++) 
	{
		float two_pi = TWO_PI;
		float radius = 2.2f;

		float angle = i * two_pi / lightCount + counter;
		lights[i].pos = glm::vec3(cosf(angle) * 2.0f, 0.4f, sinf(angle) * 2.0f);
		lights[i].radius = radius;
		lights[i].color = glm::vec3(0.5f + 0.5f * cosf(angle), 0.5f + 0.5f * sinf(angle), 0.5f);
		lights[i].intensity = 24.0f / lightCount;
	}

	glNamedBufferSubData(lightSSBO, 0, lightCount * sizeof(Light), lights.data());
}

void MainGame::UpdateCounter() {

	Uint64 now = SDL_GetPerformanceCounter();
	double frameMs = (now - frameStart) * 1000.0 / SDL_GetPerformanceFrequency();
	frameStart = now;

	counter += (float)(frameMs / 1000.0); //60fps

	
}

void MainGame::KeyInput() {

	FineTuneVariables();

	const Uint8* state = SDL_GetKeyboardState(NULL);
	bool tabPressed = state[SDL_SCANCODE_TAB];

	if (tabPressed && !previousTabState) {

		ChangeFBOShader();
	}
	previousTabState = tabPressed;

}

void MainGame::FineTuneVariables() {

	const Uint8* state = SDL_GetKeyboardState(NULL);


	if (state[SDL_SCANCODE_W]) sunPos -= sunPosXchanger; //forward

	if (state[SDL_SCANCODE_S])  sunPos += sunPosXchanger; //back

	if (state[SDL_SCANCODE_E]) sunPos += sunPosYchanger; //up
	
	if(state[SDL_SCANCODE_Q])  sunPos -= sunPosYchanger; //down

	if (state[SDL_SCANCODE_D])  sunPos -= sunPosZchanger; //right

	if (state[SDL_SCANCODE_A])  sunPos += sunPosZchanger; //left
	
	if (state[SDL_SCANCODE_UP]) planetData.rimLightIntensity += 0.05f;

	if (state[SDL_SCANCODE_DOWN]) planetData.rimLightIntensity -= 0.05f;

	if (state[SDL_SCANCODE_LEFT]) planetData.rimThickness += 0.05f;

	if (state[SDL_SCANCODE_RIGHT]) planetData.rimThickness -= 0.05f;

	planetData.rimLightIntensity = glm::clamp(planetData.rimLightIntensity, 0.0f, 50.0f);
	planetData.rimThickness = glm::clamp(planetData.rimThickness, 0.0f, 50.0f);


	
	sun.transform.SetPos(sunPos);
}