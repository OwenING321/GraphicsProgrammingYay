#include "MainGame.h"
#include "Camera.h"
#include <iostream>
#include <string>


MainGame::MainGame()
{
	_gameState = GameState::PLAY;
	_gameDisplay = new Display(); //new display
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
	
	myCamera.initCamera(glm::vec3(0, 0, -50), 70.0f, (float)_gameDisplay->getWidth()/_gameDisplay->getHeight(), 0.01f, 1000.0f);
	fboCamera.initCamera(glm::vec3(0, 30, 10), 70.0f, (float)_gameDisplay->getWidth() / _gameDisplay->getHeight(), 0.01f, 1000.0f);
	fboCamera.Pitch(90.0f);

	counter = 0.0f;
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



	//obj shaders
	shaders.push_back(ADS);
	shaders.push_back(geoShader);
	shaders.push_back(eMapShader);
	shaders.push_back(noiseShader);

	//FBO shaders
	FBOShaders.push_back(FBOShader);
	FBOShaders.push_back(FBOgreyScaleShader);
	FBOShaders.push_back(FBOinversionShader);
	FBOShaders.push_back(FBOshakeShader);
	FBOShaders.push_back(FBOsharpenShader);
}

void MainGame::initObjects() {

	monkey.mesh = new Mesh(); 
	monkey.mesh->loadModel("..\\res\\monkey3.obj");
	monkey.shader = noiseShader;//overwritten later - fix
	monkey.diffuse = lavaTexture; //overwritten later - fix


	//warp it in a way that if the textures / shaders/ whatever isnt used for an object, delete them. 
}



void MainGame::linkADS(const GameObject& obj) //LINK SHADERS???
{
	
	glm::vec3 lightPos(10.0f, 10.0f, -10.0f);
	glm::vec3 lightColor(1.0f, 1.0f, 1.0f);
	glm::vec3 objectColor(1.0f, 0.0f, 0.0f);

	
	obj.shader->setVec3("lightPos", lightPos);
	obj.shader->setVec3("lightColor", lightColor);
	obj.shader->setVec3("objectColor", objectColor);
	glm::mat4 modelMatrix = obj.transform.GetModel();
	obj.shader->setMat4("model", modelMatrix);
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

	obj.shader->setFloat("time", counter / 10);
	obj.shader->setFloat("fogDensity", 0.5);
	obj.shader->setVec3("fogColor", glm::vec3(0.2f, 0.0f, 0.4f));
	obj.shader->setFloat("maxDist", 100.0f);
	obj.shader->setFloat("minDist", 0.0f);
	obj.shader->setInt("lavaTexture", 0); //sampler2D
	obj.shader->setInt("noiseTexture", 1); //sampler2D

	lavaTexture->Bind(0);
	noiseTexture->Bind(1);

	
}

void MainGame::DrawObjects(const GameObject& obj, const Camera& camera) {

	obj.shader->Bind();
	obj.shader->Update(obj.transform, camera);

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

	if (obj.shader == noiseShader) {
		linkNoise(obj);
		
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

	//load obj, 

	objTransform();
	
	fbo.BindFBO();

	skybox.draw(&myCamera); //draw skybox

	glViewport(0, _gameDisplay->getHeight() - 600, 200, 200); //FBO screen
	monkey.shader = geoShader;

	DrawObjects(monkey, fboCamera); //draw fbo monkey
	skybox.draw(&fboCamera); //draw fbo skybox
	
	glViewport(0, 0, _gameDisplay->getWidth(), _gameDisplay->getHeight()); //non FBO scene

	monkey.shader = noiseShader; // CURRENTLY OVERWRITING OBJ CODE - FIND SOLUTION?
	DrawObjects(monkey, myCamera); //draw monkey
	
	fbo.UnbindFBO();

	RenderFBO();
	
	counter = counter + 0.01f;
		
	glEnableClientState(GL_COLOR_ARRAY); 
	glEnd();

	_gameDisplay->swapBuffer();
} 

void MainGame::objTransform() {

	monkey.transform.SetPos(glm::vec3(0.0, 0.0, 0.0));
	monkey.transform.SetRot(glm::vec3(0.0, counter * 1, 0.0));
	monkey.transform.SetScale(glm::vec3(5.0, 5.0, 5.0));
}



void MainGame::RenderFBO() {

	glDisable(GL_DEPTH_TEST);
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f); //quad white
	glClear(GL_COLOR_BUFFER_BIT);

	FBOShaders[FBOshaderCounter]->Bind(); 
	FBOShaders[FBOshaderCounter]->setFloat("time", counter); //Linked shake

	glBindVertexArray(fbo.quadVAO);
	glBindTexture(GL_TEXTURE_2D, fbo.cBO);
	glDrawArrays(GL_TRIANGLES, 0, 6);

}

void MainGame::KeyInput() {

	const Uint8* state = SDL_GetKeyboardState(NULL);
	bool tabPressed = state[SDL_SCANCODE_TAB];
	
	if (tabPressed && !previousTabState) {

		ChangeFBOShader();	
	}
	previousTabState = tabPressed;

}

void MainGame::ChangeFBOShader() {

	FBOshaderCounter++; //when tab is pressed, add to the counter - switch 
	if (FBOshaderCounter >= FBOShaders.size()) {
		
		FBOshaderCounter = 0; //go back to start of list
	}
}
