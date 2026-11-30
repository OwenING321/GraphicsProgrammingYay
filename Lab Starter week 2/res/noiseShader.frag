#version 400

layout(location = 0) out vec4 FragColour;
uniform float time;

uniform mat4 model;
uniform float maxDist; // fog max distance
uniform float minDist; // fog min distance
uniform float fogDensity;
uniform float lightStrength;
uniform vec3 fogColor;
uniform vec3 sunPos;
uniform vec3 planetColor;
uniform vec3 camPos;
uniform sampler2D noiseTexture; // noise texture
uniform sampler2D lavaTexture;  // lava texture
uniform float rimLightIntensity;
uniform float rimThickness;

in Vertex_DATA {

  vec2 tC;
  vec4 v_pos;

  vec3 v_norm;
  vec3 fragPos;
}
vs_In;

void main() {

  vec2 position = -1.0 + 3.0 * vs_In.tC;
  vec3 fragNormal = normalize(vs_In.v_norm);
  vec3 viewDir = normalize(camPos - vs_In.fragPos);
  vec3 sunDir = normalize(sunPos - vs_In.fragPos);

  // diffuse lighting from sun
  float diff = max(dot(fragNormal, sunDir), 0.0);
  diff = diff * 0.5 + 0.5; // HALF LAMBERT

  // ambient light - dark side isnt completely dark

  vec3 ambient = vec3(0.05, 0.02, 0.01);
  vec3 diffuse = diff * planetColor * lightStrength;

  vec3 lighting = (ambient + diffuse);

  float rimFactor = 1.0 - max(dot(viewDir, fragNormal), 0.0);

  float rim = pow(
      rimFactor,
      rimThickness); // Adjust the exponent to control the sharpness of the rim

  float sunFacing = max(dot(fragNormal, sunDir), 0.0);

  float atmosphere = rim * pow(sunFacing, 0.5); // pow makes glow spread further

  // NOISE
  vec4 noise = texture(noiseTexture, vs_In.tC); // noise texture

  vec2 T1 =
      vs_In.tC + vec2(1.5, -1.5) * 0.2 * time; // "time" 'animates' the texture
  vec2 T2 = vs_In.tC + vec2(-0.5, 2.0) * 0.05 * time; // as above

  T1.x += noise.x * 8; // offset change these 4 values to see the change in
  T1.y += noise.y * 2;

  T2.x -= noise.y * 0.8; // this just offsets the texture coordinates
  T2.y += noise.z * 0.8; // but allows us to offset y&z in opposite directions

  float p = texture(noiseTexture, T1).r; // get the alpha from the noise texture

  vec4 color = texture(lavaTexture,
                       T1); // coloured texture offset can here or above

  vec4 temp = color * (vec4(p) * 1.5) + color; // add/remove the last colour //

  if (temp.r > 1.0) {
    temp.bg += clamp(temp.r - 2.0, 0.0, 100.0);
  } // again play about with these
  if (temp.g > 1.0) {
    temp.rb += temp.g - 1.0;
  }
  if (temp.b > 1.0) {
    temp.rg += temp.b - 1.0;
  } // = vec2(0.0,0.0)

  FragColour = temp;
  FragColour.rgb *= lighting; // multiplies lava colours by sun direction
  FragColour.rgb += planetColor * diff * 0.3;
  // FragColour.rgb += sunColor * diff * 0.5; // add light on top of purple
  // effect

  vec3 atmosphereColor =
      vec3(0.8, 0.3, 0.4); // turn into uniform vec3(0.2f, 0.0f, 0.4f);

  FragColour.rgb += atmosphereColor * atmosphere * rimLightIntensity;

  float dist = length(camPos - vs_In.fragPos); // absolute value
  float fogFactor = clamp((maxDist - dist) / (maxDist - minDist), 0, 1);

  // FragColour = vec4(noise.rgb, 1.0);

  FragColour = mix(vec4(fogColor, FragColour.w), FragColour, fogFactor);

  // FragColour = vec4(fragNormal * 0.5 + 0.5, 1.0); //testing  if normals and
  // positions are okay
}

// A quad with the texture coordinates 0,0 on the one corner and 2,2 on the
// other corner, means the texture is tiled 4 times, 2 times in each
// direction.
//
// Now if you have the same quad with 4,4 on the other corner instead you
// have the texture tiled 16 times, 4 times in each direction.
//
// If you increase the texture coordinates without increasing the size of
// the quad you are drawing a larger portion of the texture on the same
// surface, thus making the texture itself look smaller. AND in our case
// increasing the frequncy (amount) of alpha channel information.
