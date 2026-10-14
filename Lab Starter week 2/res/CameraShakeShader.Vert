#version 330 core
//Fbo Shader

layout (location = 0) in vec2 VertexPos;
layout (location = 1) in vec2 VertexTexCoords;

out vec2 TexCoords;
uniform float time;

void main()
{

    vec4 pos = vec4(VertexPos, 0.0, 1.0);

    pos.x += cos(time * 20) * 0.02;
    pos.y += sin(time * 15) * 0.02;
    
    gl_Position = pos;

    TexCoords = VertexTexCoords;
}  