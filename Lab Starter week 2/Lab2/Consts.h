#pragma once
#include <GL/glew.h>
static const int MAX_OBJECT_COUNT = 1000; //64MB of matricies

static const GLuint POSITION_BINDING = 3; // binding point for position SSBO
static const GLuint VELOCITY_BINDING = 4; // binding point for velocity SSBO
static const GLuint MODEL_BINDING = 2; // binding point for model SSBO

static const int LOCAL_SIZE = 64; // invocations per workgroup. Must match local_size_x in move.comp
static const int SCREEN_WIDTH = 500;
static const int SCREEN_HEIGHT = 300;
static const float BOX_HEIGHT = 40.0f; // task 1: the objects bounce between y = 0 and this
static const float STAR_SPEED = 200.0f;
//terrain 

static const int TERRAIN_TEXTURE_SIZE = 512; // height map pixels per side
static const int IMAGE_LOCAL_SIZE = 16; // local_size_x and local_size_y 

static const int TERRAIN_GRID = 256; // grid vertices per side
static const float TERRAIN_SIZE = 400.0f; // world units per side.

static const GLuint HEIGHT_IMAGE_UNIT = 0; // "binding = 0" in terrain.comp
static const GLuint HEIGHT_TEXTURE_UNIT = 1; // "binding = 1" in terrain.vert

static const float LIGHT_STRENGTH = 4.0f;

static const float BLOOM_RADIUS = 3.0f;
static const float BLOOM_STRENGTH = 2.0f;
static const float BLOOM_THRESHOLD = 0.7f;

static const float AMBIENT_LIGHT = 0.05f;
static const float SHININESS = 10.0f; //was 32
static const float SPEC_STRENGTH = 0.25f;
static const float RIM_INTENSITY = 8.4f; // WAS 8.4
static const float RIM_THICKNESS = 7.0f;