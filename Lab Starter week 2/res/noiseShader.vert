#version 400

layout(location = 0) in vec3 VertexPosition;
layout(location = 1) in vec2 VertexTexCoord;
layout(location = 2) in vec3 VertexNormal;

out Vertex_DATA {
  vec2 tC;
  vec4 v_pos;

  vec3 v_norm;
  vec3 fragPos;
}
vs_Out;

uniform mat4 transform;
uniform mat4 model;

void main() {

  vs_Out.v_pos = transform * vec4(VertexPosition, 1.0);
  vs_Out.fragPos = vec3(model * vec4(VertexPosition, 1.0));
  vs_Out.v_norm = normalize(mat3(transpose(inverse(model))) * VertexNormal);
  // vs_Out.v_norm = VertexNormal;
  vs_Out.tC = VertexTexCoord;

  gl_Position = transform * vec4(VertexPosition, 1.0);
}