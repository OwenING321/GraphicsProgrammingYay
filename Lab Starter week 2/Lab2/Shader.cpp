#include "Shader.h"

Shader::Shader()
{
	shaderID = 0;

	for (unsigned int i	= 0; i < NUM_SHADERS; i++)
	{
		shaders[i] = 0;
	}
}

Shader::~Shader() {

	for (unsigned int i = 0; i < NUM_SHADERS; i++)
	{
		if (shaders[i] == 0) continue;

		glDetachShader(shaderID, shaders[i]); //detach shader from program
		glDeleteShader(shaders[i]); //delete the sahders
	}
	glDeleteProgram(shaderID); // delete the program

}

void Shader::init(const std::string& vertFile, const std::string& fragFile, const std::string& geoFile) 
{
	shaderID = glCreateProgram(); // create shader program (openGL saves as ref number)
	GLuint vertexShader = CreateShader(LoadShader(vertFile), GL_VERTEX_SHADER); // create vertex shader
	GLuint fragShader = CreateShader(LoadShader(fragFile), GL_FRAGMENT_SHADER); // create fragment shader
	

	glAttachShader(shaderID, vertexShader);

	if (!geoFile.empty()) {

		GLuint geoShader = CreateShader(LoadShader(geoFile), GL_GEOMETRY_SHADER);
		glAttachShader(shaderID, geoShader);
	}

	glAttachShader(shaderID, fragShader);

	glBindAttribLocation(shaderID, 0, "VertexPosition"); // associate attribute variable with our shader program attribute (in this case attribute vec3 position;)
	glBindAttribLocation(shaderID, 1, "VertexTexCoord");
	glBindAttribLocation(shaderID, 2, "VertexNormal");

	glLinkProgram(shaderID); //create executables that will run on the GPU shaders
	CheckShaderError(shaderID, GL_LINK_STATUS, true, "Error: Shader program linking failed"); // cheack for error

	glValidateProgram(shaderID); //check the entire program is valid
	CheckShaderError(shaderID, GL_VALIDATE_STATUS, true, "Error: Shader program not valid");

	uniforms[TRANSFORM_U] = glGetUniformLocation(shaderID, "transform"); // associate with the location of uniform variable within a program
}

void Shader::initCompute(const std::string& compFile)
{
	shaderID = glCreateProgram(); // create shader program
	GLuint computeShader = CreateShader(LoadShader(compFile), GL_COMPUTE_SHADER); // create compute shader
	glAttachShader(shaderID, computeShader);

	glLinkProgram(shaderID); //create executables that will run on the GPU shaders
	CheckShaderError(shaderID, GL_LINK_STATUS, true, "Error: Shader program linking failed"); // cheack for error

	glValidateProgram(shaderID); //check the entire program is valid
	CheckShaderError(shaderID, GL_VALIDATE_STATUS, true, "Error: Shader program not valid");
}



void Shader::Bind()
{
	glUseProgram(shaderID); //installs the program object specified by program as part of rendering state
}

void Shader::Update(const Transform& transform, const Camera& camera)
{
	glm::mat4 mvp = camera.getViewProjection() * transform.GetModel();
	glUniformMatrix4fv(uniforms[TRANSFORM_U], 1, GLU_FALSE, &mvp[0][0]);
}


GLuint Shader::CreateShader(const std::string& text, unsigned int type)
{
	GLuint shader = glCreateShader(type); //create shader based on specified type

	if (shader == 0) //if == 0 shader no created
		std::cerr << "Error type creation failed " << type << std::endl;

	const GLchar* stringSource[1]; //convert strings into list of c-strings
	stringSource[0] = text.c_str();
	GLint lengths[1];
	lengths[0] = text.length();

	glShaderSource(shader, 1, stringSource, lengths); //send source code to opengl
	glCompileShader(shader); //get open gl to compile shader code

	CheckShaderError(shader, GL_COMPILE_STATUS, false, "Error compiling shader!"); //check for compile error

	return shader;
}

const GLint Shader::GetUniformLocation(const std::string& name) { //look up stored in cache so multiple look ups are computationally less expensive

	auto found = uniformCache.find(name);

	if (found != uniformCache.end()) {
		return found->second;
	}
	GLint location = glGetUniformLocation(shaderID, name.c_str());

	uniformCache[name] = location;
	return location;
}

std::string Shader::LoadShader(const std::string& fileName)
{
	std::ifstream file;
	file.open((fileName).c_str());

	std::string output;
	std::string line;

	if (file.is_open())
	{
		while (file.good())
		{
			getline(file, line);
			output.append(line + "\n");
		}
	}
	else
	{
		//std::cerr << "Unable to load shader: " << fileName << std::endl;
	}

	return output;
}

void Shader::CheckShaderError(GLuint shader, GLuint flag, bool isProgram, const std::string& errorMessage)
{
	GLint success = 0;
	GLchar error[1024] = { 0 };

	if (isProgram)
		glGetProgramiv(shader, flag, &success);
	else
		glGetShaderiv(shader, flag, &success);

	if (success == GL_FALSE)
	{
		if (isProgram)
			glGetProgramInfoLog(shader, sizeof(error), NULL, error);
		else
			glGetShaderInfoLog(shader, sizeof(error), NULL, error);

		std::cerr << errorMessage << ": '" << error << "'" << std::endl;
	}
}

