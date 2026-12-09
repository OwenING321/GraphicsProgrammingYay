#version 450
layout(location = 0) out vec4 gPos; // COLOR_ATTACHMENT0 (gPosition)
layout(location = 1) out vec4 gNormal;
layout(location = 2) out vec4 gAlbedo;
layout(location = 3) out vec4 gEmission;
in vec3 worldPos;
in vec3 worldNormal;
in vec2 texCoord;

uniform sampler2D diffuse;

void main() {
  gPos = vec4(worldPos, 1.0);
  gEmission = vec4(0.0); // no emission

  gNormal = vec4(normalize(worldNormal), 1.0);
  gAlbedo.rgb = texture(diffuse, texCoord).rgb * 0.05f;

  gAlbedo.a = 1.0;
}