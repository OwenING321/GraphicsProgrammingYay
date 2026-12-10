#include "MainGame.h"

void MainGame::CacheUniforms()
{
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
	setPlanetParametersStatic();
	setObjectParametersStatic();

	bloomOn = glGetUniformLocation(bloomCombineShader->ID(), "isBloomEnabled");
	terrainTimeLoc = glGetUniformLocation(terrainShader->ID(), "time");
	exposureLoc = glGetUniformLocation(toneMapShader->ID(), "exposure");

}

// ------------------------------------------------------------------ SET UNIFORM PARAMETERS ------------------------------------------------------------------------------------


void MainGame::linkADS(const GameObject& obj)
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
	glBindTexture(GL_TEXTURE_CUBE_MAP, fboSkybox.GetTextureID());

	glm::mat4 modelMatrix = obj.transform.GetModel();
	obj.shader->setMat4("model", modelMatrix);
	obj.shader->setVec3("camPos", fboCamera1.getPos());
	obj.shader->setInt("skyBox", 0);
	obj.shader->setInt("texture2DMap", 1);

}

void MainGame::linkSun(const GameObject& obj) {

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

void MainGame::setPlanetParametersStatic()
{
	planetData.planetColor = glm::vec3(1.00, 0.75f, 0.30f);
	planetData.rimLightIntensity = 8.4;
	planetData.rimThickness = 2.0;
	planetData.fogColor = glm::vec3(0.2f, 0.0f, 0.4f);
	planetData.maxDist = 150.0f;
	planetData.minDist = 0.0f;
	planetData.lightStrength = 4;

	planetShader.setInt("lavaTexture", 0);
	planetShader.setInt("noiseTexture", 1);

	planetShader.GetShaderData(planetData);
}
//STAR COMPUTE SHADER
void MainGame::setStarMoveParametersStatic()
{
	starMoveData.time = counter;
	starMoveData.dt = deltaSeconds;
	starMoveData.objectCount = objectCount;
	starMove.GetShaderData(starMoveData);
}

//STAR COMPUTE SHADER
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

	bloomData.blurRadius = BLOOM_RADIUS;
	bloomData.bloomStrength = BLOOM_STRENGTH;
	bloomData.threshold = BLOOM_THRESHOLD;
	bloomComputeShader.GetShaderData(bloomData);
}

void MainGame::setObjectParametersDynamic(const GameObject& obj) //object shader 
{
	moonTexture->Bind(0);
	glm::mat4 modelMatrix = obj.transform.GetModel();
	objectData.model = modelMatrix;
	objectShader.GetShaderData(objectData);

}
void MainGame::setObjectParametersStatic()
{
	objectShader.setInt("diffuse", 0);
	objectData.lightStrength = LIGHT_STRENGTH;
	objectShader.GetShaderData(objectData);
}

void MainGame::setGeoParametersDynamic(const GameObject& obj) //DEFERRED RENDER SCENE
{
	lavaTexture->Bind(0);
	noiseTexture->Bind(1);
	moonTexture->Bind(2);

	glm::mat4 modelMatrix = obj.transform.GetModel();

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

	// other ->
	if (obj.shader == &geoPassShader)
	{
		geoData.model = modelMatrix;

		geoPassShader.GetShaderData(geoData);
	}

}

void MainGame::setGeoParametersStatic() //DEFERRED RENDER SCENE
{

	//noise Planet Geometry Pass  ->

	planetGeoPass.setInt("lavaTexture", 0);
	planetGeoPass.setInt("noiseTexture", 1);
	planetGeoPassData.fogColor = glm::vec3(0.2f, 0.0f, 0.4f);
	planetGeoPassData.maxDist = 150.0f;
	planetGeoPassData.minDist = 0.0f;
	planetGeoPass.GetShaderData(planetGeoPassData);

	//Sun Geo Pass ->

	sunGeoPass.setInt("sunTexture", 0);
	sunGeoPassData.glowIntensity = 7.0f;
	sunGeoPass.GetShaderData(sunGeoPassData);

	//Star Geo Pass ->

	starGeoPass.setInt("sunTexture", 0);
	starGeoPass.GetShaderData(starGeoPassData);

	//Default Geo Pass->

	geoPassShader.setInt("diffuse", 0);
	geoPassShader.GetShaderData(geoData);

}

void MainGame::setDeferredLightParametersDynamic()  //DEFERRED RENDER SCENE
{

	deferredLightPassData.hugePlanetPos = *hugePlanet.transform.GetPos();
	deferredLightPassData.atmosphereColor = atmosphereColors[colorCounter]; //choose the current vec3 
	deferredLightPass.GetShaderData(deferredLightPassData);
}

void MainGame::setDeferredLightParametersStatic() //DEFERRED RENDER SCENE
{

	deferredLightPass.setInt("gPosition", 0);
	deferredLightPass.setInt("gNormal", 1);
	deferredLightPass.setInt("gAlbedoSpec", 2);
	deferredLightPass.setInt("gEmission", 3);
	deferredLightPass.setInt("gDepth", 4);

	deferredLightPass.setInt("skyBox", 5);
	sunlightCount = 1;
	deferredLightPassData.lightCount = sunlightCount;
	deferredLightPassData.starLightCount = objectCount / 1.6; //dont need every light lighting
	deferredLightPassData.ambient = AMBIENT_LIGHT;
	deferredLightPassData.shininess = SHININESS;
	deferredLightPassData.specularStrength = SPEC_STRENGTH;
	deferredLightPassData.rimLightIntensity = RIM_INTENSITY;
	deferredLightPassData.rimThickness = RIM_THICKNESS;

	deferredLightPass.GetShaderData(deferredLightPassData);
}


