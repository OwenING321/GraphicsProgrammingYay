//Version number
#version 400
//Layout Qualifer

layout( location = 0 ) out vec4 fragcolor;

uniform sampler2D obj_texture;

//Unfrom variable
uniform float randColourX;
uniform float randColourY;
uniform float randColourZ;
 
 //Passing out texture coordinates
in vec2 TexCoords; 

void main()
{
//Setting each vector component to uniform varaible then setting final colour

	vec4 color;

	color = vec4(randColourX,randColourY,randColourZ,1.0);
    fragcolor = texture(obj_texture, TexCoords);
}