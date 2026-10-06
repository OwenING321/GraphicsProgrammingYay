#version 420 core

layout (location = 0) in vec3 VertexPosition;
layout (location = 1) in vec2 VertexTexCoord;
layout (location = 2) in vec3 VertexNormal;

out Vertex_DATA{
    vec2 tC;
    vec3 Normal;
    vec3 Position;
} vs_Out;

uniform mat4 model;
uniform mat4 transform;

void main()
{

    vec4 worldPos = model * vec4(VertexPosition, 1.0);

    vs_Out.tC = VertexTexCoord;
    vs_Out.Position = worldPos.xyz;
    vs_Out.Normal = mat3(transpose(inverse(model))) * VertexNormal;

    gl_Position = transform * vec4(VertexPosition, 1.0);
   
}  
