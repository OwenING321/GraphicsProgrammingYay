#version 330 core

layout(location = 0) in vec3 VertexPosition; // The input vertex position
layout(location = 1) in vec2 VertexTexCoord;
layout(location = 2) in vec3
    vertexNormal; // The input vertex normal (for lighting)

uniform mat4 model;
uniform mat4 transform;

out VERTEX_DATA {

  vec3 vertPos; // Position of the fragment in world space
  vec3 Normal;  // Normal to be used in the fragment shader
  vec2 tC;
}
vs_OUT;

void main() {
  // Transform the vertex position to world space
  vs_OUT.vertPos = vec3(model * vec4(VertexPosition, 1.0));

  // Pass the normal to the fragment shader after transforming it
  vs_OUT.Normal = mat3(transpose(inverse(model))) * vertexNormal;

  vs_OUT.tC = VertexTexCoord;
  // Project the vertex position to clip space
  gl_Position = transform * vec4(VertexPosition, 1.0);
}
