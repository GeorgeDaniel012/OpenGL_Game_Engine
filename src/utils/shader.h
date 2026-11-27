#pragma once

#include <string>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat2x2.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>

class Shader {
public:
	Shader(const char* vertShaderFile, const char* fragShaderFile, const char* geomShaderFile = nullptr);
	~Shader();

	void Use();

	void SetUniform(const char* uniformName, int value);
	void SetUniform(const char* uniformName, bool value);
	void SetUniform(const char* uniformName, float value);
	void SetUniform(const char* uniformName, glm::vec2 &value);
	void SetUniform(const char* uniformName, glm::vec3 &value);
	void SetUniform(const char* uniformName, glm::vec4 &value);
	void SetUniform(const char* uniformName, glm::mat2 &value);
	void SetUniform(const char* uniformName, glm::mat3 &value);
	void SetUniform(const char* uniformName, glm::mat4 &value);
	void SetUniform(const char* uniformName, std::vector<glm::vec3>& value);
	void SetUniform(const char* uniformName, std::vector<glm::vec4>& value);

	unsigned int programId;
private:
	static std::string LoadShader(const char* shaderFile);
};