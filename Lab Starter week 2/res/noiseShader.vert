#version 400

layout (location = 0) in vec3 VertexPosition;
layout (location = 1) in vec2 VertexTexCoord;


out Vertex_DATA{
	 vec2 tC;
	 vec4 v_pos; 
} vs_Out;



uniform mat4 transform;

void main()
{
	vs_Out.v_pos = transform * vec4(VertexPosition, 1.0);
	vs_Out.tC = VertexTexCoord;
	
	gl_Position = transform * vec4(VertexPosition, 1.0);
}