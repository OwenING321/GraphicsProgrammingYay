#version 330 core
in VERTEX_DATA {

  vec3 vertPos; // Interpolated fragment position from the vertex shader
  vec3 Normal;  // Interpolated normal
  vec2 tC;
}
vs_IN;

uniform vec3 sunPos;      // Position of the light source
uniform vec3 lightColor;  // Color of the light
uniform vec3 objectColor; // Base color of the object
uniform sampler2D sunTexture;
// uniform vec3 camPos;
uniform float ambientStrength = 0.2f;
out vec4 FragColor; // Final output color

void main() {
  // Ambient lighting
  vec3 ambient = ambientStrength * lightColor;

  // Diffuse lighting
  vec3 norm = normalize(vs_IN.Normal);
  vec3 sunDir = normalize(sunPos - vs_IN.vertPos);
  float diff = max(dot(norm, sunDir), 0.0);
  vec3 diffuse = diff * lightColor;

  // vec3 viewDir = normalize(camPos - vs_IN.vertPos);
  vec3 textureColor = texture(sunTexture, vs_IN.tC).rgb;

  // Combine results
  vec3 result = (ambient + diffuse) * objectColor * textureColor;
  FragColor = vec4(result, 1.0);
}
