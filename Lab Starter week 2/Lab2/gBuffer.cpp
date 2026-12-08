#include "gBuffer.h"

void gBuffer::CreateGbuffer()
{
	GenerateGbuffer(); 
	GenerateGbufferPosition(); //creates position buffer 
	GenerateGbufferNormal(); //creates normal buffer 
	GenerateGbufferAlbedo(); //creates Albedo buffer 
	GenerateGbufferDepth();
	GenerateGbufferEmission();

	GLenum attachments[] =
	{
		GL_COLOR_ATTACHMENT0, //Position
		GL_COLOR_ATTACHMENT1, //normal
		GL_COLOR_ATTACHMENT2, //albedo
		GL_COLOR_ATTACHMENT3, //emission

	};

	glDrawBuffers(4, attachments);

	if (glCheckFramebufferStatus(GL_FRAMEBUFFER)
		== GL_FRAMEBUFFER_COMPLETE)
	{
		std::cout << "GBuffer complete!"
			<< std::endl;
	}
	else
	{
		std::cout << "GBuffer incomplete: 0x"
			<< std::hex << glCheckFramebufferStatus(GL_FRAMEBUFFER)
			<< std::dec << std::endl;
	}

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void gBuffer::GenerateGbuffer() {
	glGenFramebuffers(1, &gBuffer);
	glBindFramebuffer(GL_FRAMEBUFFER, gBuffer);
}

void gBuffer::GenerateGbufferPosition() //why is the position 
{
	
	glGenTextures(1, &gPosition);
	glBindTexture(GL_TEXTURE_2D, gPosition);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, display.getWidth(), display.getHeight(), 0, GL_RGBA, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, gPosition, 0); //attach position buffer to gbuffer
}

void gBuffer::GenerateGbufferNormal()
{
	glGenTextures(1, &gNormal);
	glBindTexture(GL_TEXTURE_2D, gNormal);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, display.getWidth(), display.getHeight(), 0, GL_RGBA, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, gNormal, 0); //attach normal buffer to gbuffer
}

void gBuffer::GenerateGbufferAlbedo()
{
	glGenTextures(1, &gAlbedoSpec);
	glBindTexture(GL_TEXTURE_2D, gAlbedoSpec);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, display.getWidth(), display.getHeight(), 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT2, GL_TEXTURE_2D, gAlbedoSpec, 0); //attach normal buffer to gbuffer
}
void gBuffer::GenerateGbufferEmission()
{
	glGenTextures(1, &gEmission);
	glBindTexture(GL_TEXTURE_2D, gEmission);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, display.getWidth(), display.getHeight(), 0, GL_RGBA, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT3, GL_TEXTURE_2D, gEmission, 0); //attach emission 
}
void gBuffer::GenerateGbufferDepth()
{
	glGenTextures(1, &gDepth);
	glBindTexture(GL_TEXTURE_2D, gDepth);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, display.getWidth(), display.getHeight(), 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, gDepth, 0); //attach emission 
}




void gBuffer::BindGbuffer() 
{
	glBindFramebuffer(GL_FRAMEBUFFER, gBuffer);
	glEnable(GL_DEPTH_TEST);
	glClearColor(0.0f,0.0f,0.0f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
void gBuffer::UnbindGbuffer() 
{
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

//const GLuint gBuffer::GetColourTexture()
//{
//	return gPosition;
//}
//const GLuint gBuffer::GetBloomTexture()
//{
//	return bloomTexture;
//}
//const GLuint gBuffer::GetFrameBuffer() {
//	return frameBuffer;
//}

//REFERENCE: https://youtu.be/0ckE-CZpXAo?si=wSIY_SOF83yhyRuW