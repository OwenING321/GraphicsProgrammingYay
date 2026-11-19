#version 450

// One triangle big enough to cover the window. No vertex buffer: the corner
// comes from gl_VertexID, so the draw is glDrawArrays(GL_TRIANGLES, 0, 3).
const vec2 CORNERS[3] = vec2[3](
	vec2(-1.0, -1.0),
	vec2( 3.0, -1.0),
	vec2(-1.0,  3.0));

out vec2 uv;

void main()
{
	vec2 corner = CORNERS[gl_VertexID];
	uv = corner * 0.5 + 0.5;
	gl_Position = vec4(corner, 0.0, 1.0);
}
