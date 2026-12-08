#version 450

layout(location = 0) out vec4 gPos; // COLOR_ATTACHMENT0 (gPosition)
layout(location = 1) out vec4 gNormal;
layout(location = 2) out vec4 gAlbedo;
layout(location = 3) out vec4 gEmission;

in vec3 worldPos;
in vec3 worldNormal;
in vec2 texCoord;

uniform sampler2D sunTexture;

uniform float glowIntensity;

void main() {

  gPos = vec4(worldPos, 1.0);
  gNormal = vec4(normalize(worldNormal), 1.0);

  vec3 tex = texture(sunTexture, texCoord).rgb;

  gAlbedo = vec4(tex, 1.0);

  vec3 glow = tex * glowIntensity;

  gEmission = vec4(glow, 1.0);
}
