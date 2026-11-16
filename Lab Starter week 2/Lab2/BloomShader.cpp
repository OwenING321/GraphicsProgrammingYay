
#include "BloomShader.h"


void BloomShader::LinkUniforms() {

	std::cout << "Linking Bloom Shader Uniforms" << std::endl;

	uniforms.thresholdLoc = glGetUniformLocation(ID(), "threshold");
	uniforms.bloomStrengthLoc = glGetUniformLocation(ID(), "bloomStrength");
	uniforms.blurLoc = glGetUniformLocation(ID(), "blurRadius");


}

void BloomShader::GetShaderData(const BloomShaderData& data) {


	glUniform1f(uniforms.thresholdLoc, data.threshold);
	glUniform1f(uniforms.bloomStrengthLoc, data.bloomStrength);
	glUniform1f(uniforms.blurLoc, data.blurRadius);


}

//void BloomShader::DispatchBloom(BloomShaderData& data) //GPU compute shader to move objects
//{
//	
//	Bind();
//	LinkBloomShaderUniforms();
//
//	glBindImageTexture(0, fbo.cBO, 0, GL_FALSE, 0, GL_READ_ONLY, GL_RGBA32F); // read scene texture
//
//	glBindImageTexture(1, fbo.bloomBO, 0, GL_FALSE, 0, GL_READ_WRITE, GL_RGBA32F); //write scene w/ bloom
//
//	const GLuint groups = (GLuint)((objectCount + LOCAL_SIZE - 1) / LOCAL_SIZE);
//	glDispatchCompute(groups, 1, 1); // The draw reads what the dispatch wrote. Without this it may read old data.
//	glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);
//}
