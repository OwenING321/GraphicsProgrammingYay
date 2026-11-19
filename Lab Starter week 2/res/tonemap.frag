#version 450

layout(binding = 0) uniform sampler2D sceneColour;

out vec4 FragColor;
in vec2 uv;
const float GAMMA = 2.2f;

uniform float exposure;

void main() {

  vec3 color = texture(sceneColour, uv).rgb;
  color = color * exposure;
  color = color / (1.0 + color);
  color = pow(color, vec3(1.0 / GAMMA));

  FragColor = vec4(color, 1.0);
}
