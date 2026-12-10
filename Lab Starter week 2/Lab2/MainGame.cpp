#include "MainGame.h"
#include "Camera.h"
#include <iostream>
#include <string>
#include <cmath>

MainGame::MainGame()
{
	_gameState = GameState::PLAY;
	_gameDisplay = new Display(); //new display
	gBufferOn = true;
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
	delete texture;
	delete rockTexture;
	delete bumpMapTexture;
	delete noiseTexture;
	delete lavaTexture;
	delete whiteTexture;
	delete moonTexture;
	delete planet.mesh;
	delete sun.mesh;
	delete otherPlanet.mesh;
	delete smallPlanet.mesh;
	delete hugePlanet.mesh;
	delete eMapMonkey.mesh;
	delete explodingMonkey.mesh;
	delete lightShader;
	delete terrainShader;
	delete drawTerrainShader;
	delete bloomCombineShader;
	delete toneMapShader;
	delete terrainMesh;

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


void MainGame::initSystems()
{
	_gameDisplay->initDisplay(); 

	glEnable(GL_MULTISAMPLE);

	sceneFBO.GenerateFBO();
	GBuffer.CreateGbuffer();
	msaaFBO.GenerateMSAAFBO();
	sceneFBO.initQuads();

	// MAINGAME_INITILISATION.CPP
	initTextures();
	initShaders();
	initObjects();
	initCameras();
	initCameraData();
	initLightData();
	initSceneTarget();
	initGPUBuffers();

	LayoutGrid();
	CacheUniforms();
	initTerrain();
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
		float offset = float(i) * 5;
		
		float randomY = 100.0f + nextRandom01(randomState) * 150.0f; //random starting positions to make scene look more natural 
		float randomZ = -250.0f + nextRandom01(randomState) * 200.0f;
		float randomX = -100.0f + nextRandom01(randomState) * 100.0f;

		glm::vec4 startingPos = glm::vec4(randomX - offset, randomY, randomZ + offset, 0.0f);

		positions[i] = startingPos;	//set starting positions for shooting stars (top right of screen)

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



void MainGame::drawGame()
{
	_gameDisplay->clearDisplay(0.0f, 0.0f, 0.0f, 1.0f);

	Uint64 t0 = SDL_GetPerformanceCounter();

	GetCameraData();
	objTransform();
	GetLightData();

	BeginTimer(computeTimer);

	if (terrainOn)
		DispatchTerrain();

	//EndTimer();

	//updateMsTotal += msSince(t0);
	//BeginTimer(drawTimer);

	//Uint64 submitStart = SDL_GetPerformanceCounter();

	if (msaaOn)
	{
		msaaFBO.BindFBO();
	}
	else
	{
		sceneFBO.BindFBO();
	}

	//switch (mode) {

	//	//case DrawMode::CPU_UPDATE: objTransform();  break;
	//	//case DrawMode::COMPUTE_MOVE: DispatchMove(); break;
	//	//case DrawMode::COMPUTE_BLOOM: DispatchBloom(); break;

	//}
	if(terrainOn)	
	DrawTerrain();

	if (gBufferOn) {
	
		//DRAW DEFERRED RENDERED SCENE ----->

		RenderDeferredScene();
	}
	else
	{

		//DRAW FORWARD RENDERED SCENE ----->
		
		glViewport(0, 0, _gameDisplay->getWidth(), _gameDisplay->getHeight()); //non FBO view

		skybox.draw(&myCamera); //draw skybox
		planet.shader = &planetShader; //set shaders back to the forward rendered shader equivelants
		sun.shader = sunShader;

		DrawObjects(planet, myCamera); //Draw objects
		DrawObjects(sun, myCamera);

		glClear(GL_DEPTH_BUFFER_BIT); //clear so theres no interference between FBO scene and main scene
		
		glViewport(0, _gameDisplay->getHeight() - 800, 300, 250);//FBO scene bottom left

		fboSkybox.draw(&fboCamera1); 
		DrawObjects(eMapMonkey, fboCamera1);

		glViewport(0, _gameDisplay->getHeight() - 200, 300, 250);//FBO screen top left

		fboSkybox.draw(&fboCamera2); 
		DrawObjects(explodingMonkey, fboCamera2); 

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

	//if (mode == DrawMode::CPU_UPDATE)
	//	UploadTransforms();
	
	submitMsTotal += msSince(t1);
	EndTimer();

	computeMsTotal += ReadTimer(computeTimer);  
	drawMsTotal += ReadTimer(drawTimer);

	_gameDisplay->swapBuffer();
	frameIndex++;
	recordFrameTime();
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


//----------------------------------------------------DEFERRED SCENE --------------------------------------------------------------------------------


void MainGame::RenderDeferredScene()
{
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER,3,positionSSBO); //bind positionSSBO 
	DispatchStars();		//Intancing
	DeferredGeometryPass(); //geometry pass
	DeferredLightPass();   //lighting pass
	
}


void MainGame::DeferredGeometryPass() 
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

	if (smallPlanet.shader != &geoPassShader)
		smallPlanet.shader = &geoPassShader;
	DrawDeferredObject(smallPlanet, geoPassShader);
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

void MainGame::DispatchStars()
{
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, POSITION_BINDING, positionSSBO);   // read 

	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, VELOCITY_BINDING, velocitySSBO);   // read 

	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, MODEL_BINDING, modelSSBO);         // written 	

	starMove.Bind();
	setStarMoveParametersDynamic();

	const GLuint groups = (GLuint)((objectCount + LOCAL_SIZE - 1) / LOCAL_SIZE);

	glDispatchCompute(groups, 1, 1); // The draw reads what the dispatch wrote. Without this it may read old data.
	glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);
}


//----------------------------------------------------------- DRAW EFFECTS ----------------------------------------------------------------------------------------


void MainGame::DrawTerrain() {
	glBindTextureUnit(HEIGHT_TEXTURE_UNIT, heightTexture);
	drawTerrainShader->Bind();
	drawTerrainShader->setInt("heightMap", HEIGHT_TEXTURE_UNIT);
	terrainMesh->draw();
}

void MainGame::DrawInstanced(const GameObject& obj)
{
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 2, modelSSBO);
	obj.shader->Bind();
	obj.mesh->drawInstanced(objectCount);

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

// --------------------------------------------------------------------------CAMERA AND LIGHT DATA --------------------------------------------------------------------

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
		lights[i].intensity = 7.0f;
	}
	glNamedBufferSubData(lightSSBO, 0, sunlightCount * sizeof(Light), lights.data());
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

	smallPlanet.transform.SetPos(glm::vec3(cos(counter / 6) * 12.0f, 0, sin(counter / 6) * 12.0f));
	smallPlanet.transform.SetScale(glm::vec3(5.0, 5.0, 5.0));
	smallPlanet.transform.SetRot(glm::vec3(0.0, counter * 0.05, 0.0));

	otherPlanet.transform.SetPos(glm::vec3(-cos(counter / 6) * 70.0f, 0, -sin(counter / 6) * 70.0f));
	otherPlanet.transform.SetScale(glm::vec3(12.0, 12.0, 12.0));
	otherPlanet.transform.SetRot(glm::vec3(0.0, counter * 0.05, 0.0));

	hugePlanet.transform.SetPos(glm::vec3(-200.0, 130.0, 130.0));
	hugePlanet.transform.SetRot(glm::vec3(0.0, counter * 0.05, 0.0));
	hugePlanet.transform.SetScale(glm::vec3(175.0));

	sun.transform.SetRot(glm::vec3(0.0, counter * 0.1, 0.0));
	sun.transform.SetScale(glm::vec3(7.0, 7.0, 7.0));

}

// ---------------------------------------------------------------KEY INPUTS--------------------------------------------------------------------------------------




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

	if (state[SDL_SCANCODE_UP]) deferredLightPassData.rimLightIntensity += 0.05f;

	if (state[SDL_SCANCODE_DOWN]) deferredLightPassData.rimLightIntensity -= 0.05f;

	if (state[SDL_SCANCODE_LEFT]) deferredLightPassData.rimThickness += 0.05f;

	if (state[SDL_SCANCODE_RIGHT]) deferredLightPassData.rimThickness -= 0.05f;

	planetData.rimLightIntensity = glm::clamp(planetData.rimLightIntensity, 0.0f, 50.0f);
	planetData.rimThickness = glm::clamp(planetData.rimThickness, 0.0f, 50.0f);

	sun.transform.SetPos(sunPos); //write back sun Pos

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

