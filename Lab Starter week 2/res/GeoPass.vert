// JUST USE OBJECT.VERT

#version 450

layout(location = 0) in vec3 VertexPosition;
layout(location = 1) in vec2 VertexTexCoord;
layout(location = 2) in vec3 VertexNormal;

layout(std140, binding = 0) uniform CameraBlock {
  mat4 view;
  mat4 projection;
  vec3 cameraPos;
  float pad;
}
cam;

uniform mat4 model;

out vec3 worldPos;
out vec3 worldNormal;
out vec2 texCoord;

void main() {

  vec4 worldPosition = model * vec4(VertexPosition, 1.0);
  worldPos = worldPosition.xyz;

  worldNormal = normalize(mat3(model) * VertexNormal);
  texCoord = VertexTexCoord;
  gl_Position = cam.projection * cam.view * wp;
}