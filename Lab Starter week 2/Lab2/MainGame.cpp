#include "MainGame.h"
#include "Camera.h"
#include <iostream>
#include <string>


MainGame::MainGame()
{
	_gameState = GameState::PLAY;
	Display* _gameDisplay = new Display(); //new display
}

MainGame::~MainGame()
{
}

void MainGame::run()
{
	initSystems(); 
	gameLoop();
}

void MainGame::initSystems()
{
	_gameDisplay.initDisplay(); 

	fbo.GenerateFBO();
	fbo.initQuads();
	initTextures();
	initShaders();
	initObjects();
	

	myCamera.initCamera(glm::vec3(0, 0, -30), 70.0f, (float)_gameDisplay.getWidth()/_gameDisplay.getHeight(), 0.01f, 1000.0f);
	fboCamera.initCamera(glm::vec3(0, 0, -30), 70.0f, (float)_gameDisplay.getWidth() / _gameDisplay.getHeight(), 0.01f, 500.0f);
	counter = 0.0f;

}

void MainGame::initTextures() {

	texture = new Texture();
	texture->init("..\\res\\bricks.jpg");

	rockTexture = new Texture();
	rockTexture->init("..\\res\\rock.jpg");

	bumpMapTexture = new Texture();
	bumpMapTexture->init("..\\res\\n.jpg");

	vector<std::string> faces
	{
		"..\\res\\skybox\\right.jpg",
		"..\\res\\skybox\\left.jpg",
		"..\\res\\skybox\\top.jpg",
		"..\\res\\skybox\\bottom.jpg",
		"..\\res\\skybox\\front.jpg",
		"..\\res\\skybox\\back.jpg"
	};

	skybox.init(faces);
}

void MainGame::initShaders() {

	ADS = new Shader();
	ADS->init("..\\res\\ADS.vert", "..\\res\\ADS.frag");

	geoShader = new Shader();
	geoShader->init("..\\res\\shaderGeoText.vert", "..\\res\\shaderGeoText.frag", "..\\res\\shaderGeoText.geom");

	eMapShader = new Shader();
	eMapShader->init("..\\res\\eMapping.vert", "..\\res\\eMapping.frag");

	FBOShader = new Shader();
	FBOShader->init("..\\res\\FBOShader.vert", "..\\res\\FBOShader.frag");

	shaders.push_back(ADS);
	shaders.push_back(geoShader);
	shaders.push_back(eMapShader);
	shaders.push_back(FBOShader);
}

void MainGame::initObjects() {

	
	monkey.mesh = new Mesh(); 
	monkey.mesh->loadModel("..\\res\\monkey3.obj");
	monkey.shader = eMapShader;
	monkey.diffuse = rockTexture;
	

	//warp it in a way that if the textures / shaders/ whatever isnt used for an object, delete them. 
}

void MainGame::gameLoop()
{
	while (_gameState != GameState::EXIT)
	{
		processInput();
		drawGame();
	}
}

void MainGame::processInput()
{
	SDL_Event evnt;

	while(SDL_PollEvent(&evnt)) //get and process events
	{
		switch (evnt.type)
		{
			case SDL_QUIT:
				_gameState = GameState::EXIT;
				break;
		}
	}
}

void MainGame::linkADS(const GameObject& obj) //LINK SHADERS???
{
	// Define the light position
	glm::vec3 lightPos(10.0f, 10.0f, -10.0f);

	// Define the light color (white light)
	glm::vec3 lightColor(1.0f, 1.0f, 1.0f);

	// Define the object color (red object in this case)
	glm::vec3 objectColor(1.0f, 0.0f, 0.0f);

	// Set the light position uniform in your shader
	obj.shader->setVec3("lightPos", lightPos);

	// Set the light color uniform in your shader
	obj.shader->setVec3("lightColor", lightColor);

	// Set the object color uniform in your shader
	obj.shader->setVec3("objectColor", objectColor);

	glm::mat4 modelMatrix = obj.transform.GetModel();

	// Set the model matrix uniform in your shader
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
	obj.shader->setVec3("camPos", myCamera.getPos());
	obj.shader->setInt("skyBox", 0);
	obj.shader->setInt("texture2DMap", 1);

}

void MainGame::DrawObjects(const GameObject& obj) {

	obj.shader->Bind();
	obj.shader->Update(obj.transform, myCamera);

	if (obj.shader == ADS) {
		linkADS(obj);
	}
	if (obj.shader == eMapShader) //obj.shader == FBOShader
	{
		linkEMapping(obj);
	}
	if (obj.shader == geoShader) {
		linkGeo(obj);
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
	_gameDisplay.clearDisplay(0.0f, 0.0f, 0.0f, 1.0f);


	objTransform();
	glViewport(0, 0, _gameDisplay.getWidth(), _gameDisplay.getHeight());

	fbo.BindFBO();

	DrawObjects(monkey);
	skybox.draw(&myCamera);

	fbo.UnbindFBO();
	RenderFBO();

	counter = counter + 0.01f;
		
	glEnableClientState(GL_COLOR_ARRAY); 
	glEnd();

	_gameDisplay.swapBuffer();
} 

void MainGame::objTransform() {

	monkey.transform.SetPos(glm::vec3(0.0, 0.0, 0.0));
	monkey.transform.SetRot(glm::vec3(0.0, counter * 2, 0.0));
	monkey.transform.SetScale(glm::vec3(5.0, 5.0, 5.0));
}



void MainGame::RenderFBO() {

	glDisable(GL_DEPTH_TEST);
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f); //quad white
	glClear(GL_COLOR_BUFFER_BIT);

	FBOShader->Bind();
	glBindVertexArray(fbo.quadVAO);
	glBindTexture(GL_TEXTURE_2D, fbo.cBO);
	glDrawArrays(GL_TRIANGLES, 0, 6);

}
