#version 450

// FXAA: smooths jagged edges in the finished picture. It runs on display values
// (after tone mapping and gamma), because it finds edges by how different the
// brightness of neighbouring pixels looks.
layout (binding = 0) uniform sampler2D displayColour;   // DISPLAY_COLOUR_UNIT in MainGame.cpp

in vec2 uv;

out vec4 FragColour;

const vec3 LUMA_WEIGHTS = vec3(0.299, 0.587, 0.114);   // how bright a colour looks: green most, blue least
const float EDGE_THRESHOLD = 0.125;      // a pixel is on an edge if its contrast is over this share of the brightest neighbour
const float EDGE_THRESHOLD_MIN = 0.0625; // but never skip less than this, or noise in dark areas counts as edges
const float DIRECTION_REDUCE = 0.03125;  // stops the step below from dividing by nearly zero on a faint edge
const float SPAN_MAX = 8.0;              // longest blur along an edge, in pixels

float luma(vec3 colour)
{
	return dot(colour, LUMA_WEIGHTS);
}

void main()
{
	vec2 texel = vec2(1.0) / vec2(textureSize(displayColour, 0));   // the size of one pixel in uv

	// 1. the centre and the four diagonal neighbours. "up" is +v.
	vec3 centre = texture(displayColour, uv).rgb;
	float lumaCentre = luma(centre);
	float lumaUpLeft    = luma(texture(displayColour, uv + vec2(-1.0,  1.0) * texel).rgb);
	float lumaUpRight   = luma(texture(displayColour, uv + vec2( 1.0,  1.0) * texel).rgb);
	float lumaDownLeft  = luma(texture(displayColour, uv + vec2(-1.0, -1.0) * texel).rgb);
	float lumaDownRight = luma(texture(displayColour, uv + vec2( 1.0, -1.0) * texel).rgb);

	// 2. the darkest and brightest of the five. Not much between them: not an edge, leave it alone.
	float lumaMin = min(lumaCentre, min(min(lumaUpLeft, lumaUpRight), min(lumaDownLeft, lumaDownRight)));
	float lumaMax = max(lumaCentre, max(max(lumaUpLeft, lumaUpRight), max(lumaDownLeft, lumaDownRight)));
	float contrast = lumaMax - lumaMin;
	if (contrast < max(EDGE_THRESHOLD_MIN, lumaMax * EDGE_THRESHOLD))
	{
		FragColour = vec4(centre, 1.0);
		return;
	}

	// 3. which way the edge runs: at right angles to the way the brightness changes
	float changeAcross = (lumaUpRight + lumaDownRight) - (lumaUpLeft + lumaDownLeft);   // right minus left
	float changeUp     = (lumaUpLeft + lumaUpRight) - (lumaDownLeft + lumaDownRight);   // up minus down
	vec2 edgeDirection = vec2(-changeUp, changeAcross);

	// scale it so its smaller part is about one pixel, then limit how long it can get
	float average = (lumaUpLeft + lumaUpRight + lumaDownLeft + lumaDownRight) * 0.25;
	float reduce = max(average * DIRECTION_REDUCE, DIRECTION_REDUCE);
	float scale = 1.0 / (min(abs(edgeDirection.x), abs(edgeDirection.y)) + reduce);
	edgeDirection = clamp(edgeDirection * scale, vec2(-SPAN_MAX), vec2(SPAN_MAX)) * texel;

	// 4. two taps along the edge, then four. Averaging along the edge softens the staircase.
	vec3 twoTaps = 0.5 * (texture(displayColour, uv + edgeDirection * (1.0 / 3.0 - 0.5)).rgb
	                    + texture(displayColour, uv + edgeDirection * (2.0 / 3.0 - 0.5)).rgb);
	vec3 fourTaps = 0.5 * twoTaps + 0.25 * (texture(displayColour, uv + edgeDirection * -0.5).rgb
	                                      + texture(displayColour, uv + edgeDirection * 0.5).rgb);

	// 5. the four-tap blur reaches further. If it strayed outside the local brightness range
	// it has pulled in something that is not part of this edge, so use the shorter blur.
	float lumaFour = luma(fourTaps);
	if (lumaFour < lumaMin || lumaFour > lumaMax)
		FragColour = vec4(twoTaps, 1.0);
	else
		FragColour = vec4(fourTaps, 1.0);
}
