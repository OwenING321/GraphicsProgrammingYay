#include "FBO.h"

const static int SCREEN_WIDTH = 500;
const static int SCREEN_HEIGHT = 300;



void FBO::GenerateFBO()  //lab "GenerateFBO" but broken up into smaller helpers
{
	CreateFrameBuffer();
	CreateColorTexture();
	CreateBloomTexture();
	CreateDepthBuffer();
	CheckComplete();
}

//NOT NEEDED ->
void FBO::GenerateMSAAFBO() 
{
	CreateFrameBuffer();
	CreateMSAAColourBuffer();
	CreateMSAADepthBuffer();
	CheckComplete();
}


void FBO::CreateFrameBuffer() 
{
	glGenFramebuffers(1, &frameBuffer); //Generate fbo
	glBindFramebuffer(GL_FRAMEBUFFER, frameBuffer); //Bind
}

void FBO::CreateColorTexture()
{
	GLenum attachments[] =
	{
		GL_COLOR_ATTACHMENT0,
		GL_COLOR_ATTACHMENT1
	};

	glDrawBuffers(2, attachments);

	glGenTextures(1, &colourTexture);
	glBindTexture(GL_TEXTURE_2D, colourTexture);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, display.getWidth(), display.getHeight(), 0, GL_RGBA, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, colourTexture, 0); //attach Color buffer to frame buffer
}
void FBO::CreateBloomTexture()
{
	glGenTextures(1, &bloomTexture);
	glBindTexture(GL_TEXTURE_2D, bloomTexture);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, display.getWidth(), display.getHeight(), 0, GL_RGBA, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, bloomTexture, 0); //attach Bloom buffer to frame buffer
}

void FBO::CreateDepthBuffer()
{
	glGenRenderbuffers(1, &depthStencilRBO);
	glBindRenderbuffer(GL_RENDERBUFFER, depthStencilRBO);
	glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, display.getWidth(), display.getHeight());
	glBindRenderbuffer(GL_RENDERBUFFER, 0);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, depthStencilRBO); //Attach depth and stencil
}


void FBO::CreateMSAAColourBuffer()
{
	glGenRenderbuffers(1, &colourRenderbuffer);

	glBindRenderbuffer(GL_RENDERBUFFER,colourRenderbuffer);

	glRenderbufferStorageMultisample(GL_RENDERBUFFER,8,GL_RGBA16F, display.getWidth(), display.getHeight());

	glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_RENDERBUFFER,colourRenderbuffer);
}

void FBO::CreateMSAADepthBuffer()
{
	glGenRenderbuffers(1, &depthRenderBuffer);

	glBindRenderbuffer(GL_RENDERBUFFER, depthRenderBuffer);

	glRenderbufferStorageMultisample(GL_RENDERBUFFER, 8, GL_DEPTH_COMPONENT24, display.getWidth(), display.getHeight());

	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depthRenderBuffer);
}
void FBO::CheckComplete()
{

	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE)
		std::cout << "FRAME BUFFER : frame buffer is complete!" << std::endl;

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

const GLuint FBO::GetColourTexture()
{
	return colourTexture;
}
const GLuint FBO::GetBloomTexture()
{
	return bloomTexture;
}
const GLuint FBO::GetFrameBuffer() {
	return frameBuffer;
}


void FBO::BindFBO() {

	glBindFramebuffer(GL_FRAMEBUFFER, frameBuffer);
	glEnable(GL_DEPTH_TEST);
	glClearColor(0.5f, 0.5f, 0.5f, 0.5f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

}

void FBO::UnbindFBO() {

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void FBO::initQuads() {

	float quadVertices[] = {
		//positions   // texCoords
		-1.0f,  1.0f,  0.0f, 1.0f,
		-1.0f, -1.0f,  0.0f, 0.0f,
		 1.0f, -1.0f,  1.0f, 0.0f,

		-1.0f,  1.0f,  0.0f, 1.0f,
		 1.0f, -1.0f,  1.0f, 0.0f,
		 1.0f,  1.0f,  1.0f, 1.0f
	};

	//cube VAO 

	glGenVertexArrays(1, &quadVAO);
	glGenBuffers(1, &quadVBO);
	glBindVertexArray(quadVAO);
	glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), &quadVertices, GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);

	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));



}

