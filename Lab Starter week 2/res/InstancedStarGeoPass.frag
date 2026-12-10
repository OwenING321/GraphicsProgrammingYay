#version 450

layout(location = 0) out vec4 gPos;
layout(location = 1) out vec4 gNormal;
layout(location = 2) out vec4 gAlbedo;
layout(location = 3) out vec4 gEmission;

in vec3 worldPos;
in vec3 worldNormal;
in vec2 texCoord;

uniform sampler2D sunTexture;
uniform vec3 shootingStarColor;

uniform float glowIntensity;
void main() {

  gPos = vec4(worldPos, 1.0);
  gNormal = vec4(normalize(worldNormal), 1.0);

  vec3 tex = texture(sunTexture, texCoord).rgb;

  gAlbedo = vec4(tex, 1.0);

  gEmission = vec4(0.2, 0.5, 0.9, 1.0); // same colour as the light it produces
}
