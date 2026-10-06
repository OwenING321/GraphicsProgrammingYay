#version 420 core


layout( location = 0 ) out vec4 FragColor;

in Vertex_DATA
{
	vec2 tC;
    vec3 Normal;
    vec3 Position;

} vert_in;

uniform vec3 camPos;
uniform samplerCube skyBox;
layout (binding = 1) uniform sampler2D texture2DMap;

void main() {

    vec3 I = normalize(vert_in.Position - camPos); //vector from the camera to the fragment
    vec3 R = reflect(I, normalize(vert_in.Normal)); //reflection vector fron the incident vector

    vec4 color = vec4(texture(skyBox, R).rgb, 1.0);

    vec3 diffuse = texture(texture2DMap, vert_in.tC).rgb; //get the colour from the texture

    vec3 finalColor = mix(diffuse, color.rgb, 0.8); //mix the colour from the texture and the skybox

    FragColor = vec4(finalColor, 1.0);
   
}