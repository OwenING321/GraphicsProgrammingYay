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

enum class GameState{PLAY, EXIT};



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
	void DrawObjects(const GameObject& obj, const Camera& camera);
	void linkNoise(const GameObject& obj);
	void initSystems();
	void processInput();
	void gameLoop();
	void drawGame();
	void initObjects();
	void initTextures();
	void initShaders();
	//void GenerateFBO();
	//void BindFBO();
	//void UnbindFBO();
	//void initQuads();
	void RenderFBO();
	void KeyInput();
	void ChangeFBOShader();
	

	Display* _gameDisplay;
	GameState _gameState;
	FBO fbo;

	GameObject monkey;
	GameObject ball;

	Camera myCamera;
	Camera fboCamera;
	Skybox skybox;

	Texture* texture;
	Texture* rockTexture;
	Texture* bumpMapTexture;
	Texture* lavaTexture;
	Texture* noiseTexture;

	Shader* ADS;
	Shader* eMapShader;
	Shader* geoShader;
	Shader* FBOShader;
	Shader* FBOgreyScaleShader;
	Shader* FBOinversionShader;
	Shader* FBOshakeShader;
	Shader* FBOsharpenShader;
	Shader* noiseShader;

	Transform transform;


	//FBO



	float counter;
	int FBOshaderCounter = 0;
	bool previousTabState = false;
};

