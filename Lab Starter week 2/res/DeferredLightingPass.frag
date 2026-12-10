#version 450

// One light. std430 layout:
//   vec3 position   offset 0   (vec3 aligns to 16, but nothing before it)
//   float radius    offset 12  (fills the gap after the vec3)
//   vec3 colour     offset 16
//   float intensity offset 28
//   size 32 bytes, stride 32 in the array
// Keep the float straight after each vec3. Move the floats to the end and
// std430 pads each vec3 to 16 bytes, the struct becomes 48 bytes, and your
// C++ struct no longer matches. Read the buffer back to prove it (task 4).

struct Light {
  vec3 position;
  float radius;
  vec3 colour;
  float intensity;
};

// Bound with glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, lightSSBO).
// Unsized array: the buffer can hold as many lights as you allocated.
layout(std430, binding = 1) readonly buffer LightBlock { Light lights[]; };

// Same block as the vertex shader. The declaration must match word for word.
layout(std140, binding = 0) uniform CameraBlock {
  mat4 view;
  mat4 projection;
  vec3 cameraPos;
  float pad;
}
cam;
layout(std430, binding = 3) readonly buffer
    StarPositions { // give star positions to shader using the positionSSBO
  vec4 starPosition[];
};
// How many of the allocated lights are live this frame. Set from C++ each
// frame. Lets you scale the count up without reallocating the buffer.
uniform int lightCount;
uniform int starLightCount;
// read from gBuffer
uniform sampler2D gNormal;
uniform sampler2D gPosition;
uniform sampler2D gAlbedoSpec;
uniform sampler2D gEmission;
uniform sampler2D gDepth;

in vec2 TexCoords;
out vec4 FragColour;

uniform samplerCube skyBox;

uniform float AMBIENT; // ambient light - dark side isnt completely dark
uniform float SHININESS;
uniform float SPECULAR_STRENGTH;
uniform float rimLightIntensity;
uniform float rimThickness;
uniform vec3 hugePlanetPos;
uniform vec3 atmosphereColor;

void main() {

  vec3 worldPos = texture(gPosition, TexCoords).rgb;
  vec3 normal = normalize(texture(gNormal, TexCoords).rgb);
  vec3 albedo = texture(gAlbedoSpec, TexCoords).rgb;
  vec3 viewDir = normalize(cam.cameraPos - worldPos);
  vec3 sunPos = lights[0].position.xyz;
  vec3 sunDir = normalize(sunPos - worldPos);
  vec3 emission = texture(gEmission, TexCoords).rgb;
  float depth = texture(gDepth, TexCoords).r;

  if (depth > 0.99999) {
    FragColour = texture(skyBox, normalize(vec3(TexCoords, 1.0)));
    return;
  }

  // sun Dir is the deferred lights
  float specular = texture(gAlbedoSpec, TexCoords).a;

  float rimFactor = 1.0 - max(dot(viewDir, normal), 0.0);

  float rim = pow(rimFactor, rimThickness);
  // Adjust the exponent to control the sharpness of the rim

  float sunFacing = max(dot(normal, sunDir), 0.0);

  float atmosphere = rim * pow(sunFacing, 0.5);
  // pow makes glow spread further
  vec3 hugePlanetGlow = vec3(0.2, 0.5, 0.9);

  vec3 atmosphereGlow = atmosphere * atmosphereColor * rimLightIntensity;
  emission += atmosphereGlow * 0.1f;

  vec3 result = AMBIENT * albedo;

  // Every fragment loops over every light

  // SHOOTING STAR LIGHTS
  for (int i = 0; i < starLightCount; i++) {

    vec3 lightPos = starPosition[i].xyz; // get pos of every star
    float camXPos = 90;
    float starRadius = 50.0f;

    // dont light if close which skips expensive light calculations

    float distX = abs(lightPos.x - worldPos.x);
    float distY = abs(lightPos.y - worldPos.y);
    float distZ = abs(lightPos.z - worldPos.z);

    if (distX > starRadius || distY > starRadius || distZ > starRadius)
      continue;

    if (lightPos.x >= camXPos + 10) { // dont light any that are behind camera
      continue;
    }

    vec3 toStarLight = lightPos - worldPos;
    float distanceToStars = length(toStarLight);
    float starDistToHugePlanet = length(lightPos - hugePlanetPos);

    float starLightIntenisty = 1.0f;

    if (starDistToHugePlanet < 200) {

      starLightIntenisty =
          15.0f; // Light up the big planet if the star is close
    }

    vec3 L = toStarLight / distanceToStars;

    // Linear falloff squared : 1 at the light, 0 at the radius

    float att = 1.0 - distanceToStars / starRadius;

    att = att * att;

    float ndl = max(dot(normal, L), 0.0);

    //  // Blinn - Phong specular
    vec3 H = normalize(L + viewDir);
    float spec = pow(max(dot(normal, H), 0.0), SHININESS);

    vec3 starColour = vec3(0.2, 0.5, 0.9);
    //  orange Light

    result += starColour * starLightIntenisty * att *
              (albedo * ndl + vec3(SPECULAR_STRENGTH * specular * spec));
  }

  // SUN LIGHT
  for (int i = 0; i < lightCount; i++) {

    vec3 toLight = lights[i].position - worldPos;
    float dist = length(toLight);

    if (dist > lights[i].radius) {
      atmosphereGlow *= 0.3; // dull the rim lighting if its far away
      continue;
    }
    vec3 L = toLight / dist;

    //  Linear falloff squared : 1 at the light, 0 at the radius

    float att = 1.0 - dist / lights[i].radius;

    att = att * att;

    float ndl = max(dot(normal, L), 0.0);

    // Blinn - Phong specular
    vec3 H = normalize(L + viewDir);
    float spec = pow(max(dot(normal, H), 0.0), SHININESS);

    vec3 lightRGB = lights[i].colour * lights[i].intensity * att;
    result +=
        lightRGB * (albedo * ndl + vec3(SPECULAR_STRENGTH * specular * spec));
  }

  FragColour = vec4(result + atmosphereGlow + emission, 1.0);
}