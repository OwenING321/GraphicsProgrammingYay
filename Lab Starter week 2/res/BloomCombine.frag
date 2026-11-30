#version 330 core

in vec2 TexCoords; // in from FBOShader.vert

uniform sampler2D screenTexture; // The texture of the scene
uniform sampler2D bloomTexture;  // The texture of the bloom effect
uniform bool isBloomEnabled;
out vec4 FragColor; // Final output color

void main() {

  vec3 screen = texture(screenTexture, TexCoords).rgb;
  vec3 bloom = texture(bloomTexture, TexCoords).rgb;

  if (!isBloomEnabled) {
    bloom = vec3(0.0); // remove bloom effect
  }
  FragColor =
      vec4(screen + bloom, 1.0); // Combine the screen and bloom textures

  // FragColor = vec4(screen, 1.0); // Combine the screen and bloom textures
}
