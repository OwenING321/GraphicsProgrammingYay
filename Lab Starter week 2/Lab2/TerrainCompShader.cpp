
#include "TerrainCompShader.h"


void TerrainCompShader::LinkUniforms() {

	std::cout << "Linking Bloom Shader Uniforms" << std::endl;

	uniforms.thresholdLoc = glGetUniformLocation(ID(), "threshold");
	uniforms.bloomStrengthLoc = glGetUniformLocation(ID(), "bloomStrength");
	uniforms.blurLoc = glGetUniformLocation(ID(), "blurRadius");
}

void TerrainCompShader::GetShaderData(const BloomShaderData& data) {


	glUniform1f(uniforms.thresholdLoc, data.threshold);
	glUniform1f(uniforms.bloomStrengthLoc, data.bloomStrength);
	glUniform1f(uniforms.blurLoc, data.blurRadius);


}
