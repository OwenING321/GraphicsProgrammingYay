#version 450
layout(location = 0) out vec4 gPos; // COLOR_ATTACHMENT0 (gPosition)
layout(location = 1) out vec4 gNormal;
layout(location = 2) out vec4 gAlbedo;

in vec3 worldPos;
in vec3 worldNormal;
in vec2 texCoord;

uniform sampler2D lavaTexture;

void main() {
  gPos = vec4(worldPos, 1.0);
  gNormal = vec4(normalize(worldNormal), 1.0);
  gAlbedo.rgb = texture(lavaTexture, texCoord).rgb;
  gAlbedo.a = 1.0;
  // gAlbedo.rgb = texture(diffuseTexture, texCoord).rgb;
  // gAlbedo.a = texture(specTexture, texCoord).r;
}