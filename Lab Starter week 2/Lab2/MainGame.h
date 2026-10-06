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

	void linkADS(const GameObject& obj);
	void linkGeo(const GameObject& obj);
	void linkBumpMapping(const GameObject& obj);
	void DrawObjects(const GameObject& obj);
	void initSystems();
	void processInput();
	void gameLoop();
	void drawGame();
	void initObjects();
	void initTextures();
	void initShaders();

	Display _gameDisplay;
	GameState _gameState;


	GameObject monkey;
	Camera myCamera;
	Skybox skybox;

	Texture* texture;
	Texture* rockTexture;
	Texture* bumpMapTexture;

	Shader* ADS;
	Shader* eMapShader;
	Shader* geoShader;

	Transform transform;

	float counter;
};

