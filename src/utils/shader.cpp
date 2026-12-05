#include "shader.h"
#include <glad/glad.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <glm/gtc/type_ptr.hpp>

Shader::Shader(const char* vertShaderFile, const char* fragShaderFile, const char* geomShaderFile)
{
	int success;
	char infoLog[512];

	programId = glCreateProgram();
	unsigned int vertShader;
	unsigned int fragShader;
	unsigned int geomShader;

	if (vertShaderFile && strlen(vertShaderFile) != 0) {
		std::string vertShaderSourceStr = LoadShader(vertShaderFile);
		const char* vertShaderSource = vertShaderSourceStr.c_str();
		vertShader = glCreateShader(GL_VERTEX_SHADER);
		glShaderSource(vertShader, 1, &vertShaderSource, NULL);
		glCompileShader(vertShader);

		glGetShaderiv(vertShader, GL_COMPILE_STATUS, &success);
		if (!success) {
			glGetShaderInfoLog(vertShader, 512, NULL, infoLog);
			std::cout << "Could not compile vertex shader: " << std::endl;
			std::cout << infoLog << std::endl;
			exit(-1);
		}

		glAttachShader(programId, vertShader);
	}

	if (fragShaderFile && strlen(fragShaderFile) != 0) {
		std::string fragShaderSourceStr = LoadShader(fragShaderFile);
		const char* fragShaderSource = fragShaderSourceStr.c_str();
		fragShader = glCreateShader(GL_FRAGMENT_SHADER);
		glShaderSource(fragShader, 1, &fragShaderSource, NULL);
		glCompileShader(fragShader);

		glGetShaderiv(fragShader, GL_COMPILE_STATUS, &success);
		if (!success) {
			glGetShaderInfoLog(fragShader, 512, NULL, infoLog);
			std::cout << "Could not compile fragment shader: " << std::endl;
			std::cout << infoLog << std::endl;
			exit(-1);
		}

		glAttachShader(programId, fragShader);
	}

	if (geomShaderFile && strlen(geomShaderFile) != 0) {
		std::string geomShaderSourceStr = LoadShader(geomShaderFile);
		const char* geomShaderSource = geomShaderSourceStr.c_str();
		geomShader = glCreateShader(GL_GEOMETRY_SHADER);
		glShaderSource(geomShader, 1, &geomShaderSource, NULL);
		glCompileShader(geomShader);

		glGetShaderiv(geomShader, GL_COMPILE_STATUS, &success);
		if (!success) {
			glGetShaderInfoLog(geomShader, 512, NULL, infoLog);
			std::cout << "Could not compile geometry shader: " << std::endl;
			std::cout << infoLog << std::endl;
			exit(-1);
		}

		glAttachShader(programId, geomShader);
	}

	glLinkProgram(programId);
	glGetProgramiv(programId, GL_LINK_STATUS, &success);
	if (!success) {
		std::cout << "Could not link program" << std::endl;
		exit(-1);
	}

	if (vertShaderFile && strlen(vertShaderFile) != 0)
		glDeleteShader(vertShader);
	if (fragShaderFile && strlen(fragShaderFile) != 0)
		glDeleteShader(fragShader);
	if (geomShaderFile && strlen(geomShaderFile) != 0)
		glDeleteShader(geomShader);
}

Shader::~Shader()
{
}

void Shader::Use()
{
	glUseProgram(programId);
}

void Shader::SetUniform(const char* uniformName, int value)
{
	int loc = glGetUniformLocation(programId, uniformName);
	glUniform1i(loc, value);
}

void Shader::SetUniform(const char* uniformName, bool value)
{
	int loc = glGetUniformLocation(programId, uniformName);
	glUniform1i(loc, value);
}

void Shader::SetUniform(const char* uniformName, float value)
{
	int loc = glGetUniformLocation(programId, uniformName);
	glUniform1f(loc, value);
}

void Shader::SetUniform(const char* uniformName, glm::vec2& value)
{
	int loc = glGetUniformLocation(programId, uniformName);
	glUniform2f(loc, value.x, value.y);
}

void Shader::SetUniform(const char* uniformName, glm::vec3& value)
{
	int loc = glGetUniformLocation(programId, uniformName);
	glUniform3f(loc, value.x, value.y, value.z);
}

void Shader::SetUniform(const char* uniformName, glm::vec4& value)
{
	int loc = glGetUniformLocation(programId, uniformName);
	glUniform4f(loc, value.x, value.y, value.z, value.w);
}

void Shader::SetUniform(const char* uniformName, glm::mat2& value)
{
	int loc = glGetUniformLocation(programId, uniformName);
	glUniformMatrix2fv(loc, 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::SetUniform(const char* uniformName, glm::mat3& value)
{
	int loc = glGetUniformLocation(programId, uniformName);
	glUniformMatrix3fv(loc, 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::SetUniform(const char* uniformName, glm::mat4& value)
{
	int loc = glGetUniformLocation(programId, uniformName);
	glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::SetUniform(const char* uniformName, std::vector<glm::vec3>& value)
{
	if (value.empty()) return;

	int loc = glGetUniformLocation(programId, uniformName);
	glUniform3fv(loc, value.size(), glm::value_ptr(value[0]));
}

void Shader::SetUniform(const char* uniformName, std::vector<glm::vec4>& value)
{
	int loc = glGetUniformLocation(programId, uniformName);
	glUniform4fv(loc, value.size(), glm::value_ptr(value[0]));
}

std::string Shader::LoadShader(const char* shaderFile)
{
	std::ifstream file(shaderFile);

	if (!file.is_open()) {
		std::cout << "Could not open file: " << shaderFile << std::endl;
		exit(-1);
	}

	std::stringstream buffer;
	buffer << file.rdbuf();

	return buffer.str();
}
