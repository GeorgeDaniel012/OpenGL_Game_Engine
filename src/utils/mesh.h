#pragma once

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <string>
#include <vector>
#include <assimp/scene.h>
#include "shader.h"

struct Vertex {
	glm::vec3 position;
	glm::vec3 normal;
	glm::vec2 texCoords;
};

struct Texture {
	unsigned int id;
	std::string type;
};

struct Material {
	std::string name;
	glm::vec4 ambientColor;
	glm::vec4 diffuseColor;
	glm::vec4 specularColor;
	glm::vec4 emissiveColor;
	std::vector<Texture> textures;
};

class Mesh {
public:
	Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices, Material& material);
	Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices, Material& material,
		glm::vec3 boundingSphereCenter, float boundingSphereRadius);

	std::vector<Vertex> vertices;
	std::vector<unsigned int> indices;
	Material material;

	void Render(Shader* shader);
private:
	void GenerateArraysBuffers();

	unsigned int VAO, VBO, EBO;
	glm::vec3 boundingSphereCenter;
	float boundingSphereRadius;
};

class Model {
public:
	Model(std::string path);

	void Draw(Shader* shader);
private:
	std::vector<Mesh> meshes;
	std::string dir;

	void ProcessNode(aiNode* node, const aiScene *scene);
	Mesh ProcessMesh(aiMesh* mesh, const aiScene *scene);
	std::vector<Texture> GetMaterialTextures(aiMaterial* mat, aiTextureType type);
};