#version 450
layout(location = 0) out vec4 gPos; // COLOR_ATTACHMENT0 (gPosition)
layout(location = 1) out vec4 gNormal;
layout(location = 2) out vec4 gAlbedo;
layout(location = 3) out vec4 gEmission;

in vec3 worldPos;
in vec3 worldNormal;
in vec2 texCoord;

uniform float maxDist; // fog max distance
uniform float minDist; // fog min distance
uniform vec3 fogColor;
uniform vec3 camPos;
uniform float time;
uniform sampler2D lavaTexture;
uniform sampler2D noiseTexture; // noise texture

void main() {
  gPos = vec4(worldPos, 1.0);
  gNormal = vec4(normalize(worldNormal), 1.0);

  gEmission = vec4(0.0); // no emission for planet

  vec4 noise = texture(noiseTexture, texCoord); // noise texture

  vec2 T1 =
      texCoord + vec2(1.5, -1.5) * 0.1 * time; // "time" 'animates' the texture
  vec2 T2 = texCoord + vec2(-0.5, 2.0) * 0.05 * time; // as above

  T1.x += noise.x * 8; // offset change these 4 values to see the change in
  T1.y += noise.y * 2;

  T2.x -= noise.y * 0.8; // this just offsets the texture coordinates
  T2.y += noise.z * 0.8; // but allows us to offset y&z in opposite directions

  float p = texture(noiseTexture, T1).r; // get the alpha from the noise texture

  vec4 color = texture(lavaTexture,
                       T1); // coloured texture offset can here or above

  vec4 temp = color * (vec4(p) * 0.2) + color; // add/remove the last colour //

  if (temp.r > 1.0) {
    temp.bg += clamp(temp.r - 2.0, 0.0, 100.0);
  } // again play about with these
  if (temp.g > 1.0) {
    temp.rb += temp.g - 1.0;
  }
  if (temp.b > 1.0) {
    temp.rg += temp.b - 1.0;
  } // = vec2(0.0,0.0)

  vec3 atmosphereColor =
      vec3(0.8, 0.3, 0.4); // turn into uniform vec3(0.2f, 0.0f, 0.4f);

  gAlbedo.rgb = temp.rgb;

  float dist = length(camPos - worldPos); // absolute value
  float fogFactor = clamp((maxDist - dist) / (maxDist - minDist), 0, 1);

  gAlbedo.rgb = mix(fogColor, gAlbedo.rgb, fogFactor);

  gAlbedo.a = 1.0;
}