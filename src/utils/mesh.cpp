#include <glad/glad.h>
#include <iostream>
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include "texture_manip.h"
#include "mesh.h"

Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices, Material& material)
	: vertices(vertices), indices(indices), material(material)
{
	GenerateArraysBuffers();
}

Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices, Material& material,
	glm::vec3 boundingSphereCenter, float boundingSphereRadius)
	: vertices(vertices), indices(indices), material(material),
	boundingSphereCenter(boundingSphereCenter), boundingSphereRadius(boundingSphereRadius)
{
	GenerateArraysBuffers();
}

void Mesh::GenerateArraysBuffers()
{
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(Vertex) * vertices.size(), &vertices[0], GL_STATIC_DRAW);

	glGenBuffers(1, &EBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * indices.size(), &indices[0], GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoords));
	glEnableVertexAttribArray(2);

	glBindVertexArray(0);
}

void Mesh::Render(Shader* shader)
{
	int currTexture = 0;
	int diffuseNr = 0;
	int specularNr = 0;
	std::string currTypeNr;

	for (auto &texture : material.textures) {
		glActiveTexture(GL_TEXTURE0 + currTexture);

		if (texture.type == "texture_diffuse") {
			currTypeNr = std::to_string(diffuseNr);
			diffuseNr++;
		}
		else if (texture.type == "texture_specular") {
			currTypeNr = std::to_string(specularNr);
			specularNr++;
		}
		else continue;

		std::string uniformName = "mat_" + texture.type + currTypeNr;

		shader->SetUniform(uniformName.c_str(), currTexture);
		glBindTexture(GL_TEXTURE_2D, texture.id);

		currTexture++;
	}

	glActiveTexture(GL_TEXTURE0);

	glBindVertexArray(VAO);
	glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);

	glBindVertexArray(0);
}


Model::Model(std::string path)
{
	Assimp::Importer import;
	const aiScene* scene = import.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs);

	if (!scene || !scene->mRootNode || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) {
		std::cout << "Failed to load model: " << import.GetErrorString() << std::endl;
		return;
	}

	dir = path.substr(0, path.find_last_of('/'));

	ProcessNode(scene->mRootNode, scene);
}

void Model::Draw(Shader* shader)
{
	for (auto& mesh : meshes) {
		mesh.Render(shader);
	}
}

void Model::ProcessNode(aiNode* node, const aiScene* scene)
{
	for (int i = 0; i < node->mNumMeshes; i++) {
		aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
		meshes.push_back(ProcessMesh(mesh, scene));
	}

	for (int i = 0; i < node->mNumChildren; i++) {
		ProcessNode(node->mChildren[i], scene);
	}
}

Mesh Model::ProcessMesh(aiMesh* mesh, const aiScene* scene)
{
	std::vector<Vertex> vertices;
	std::vector<unsigned int> indices;
	Material material;

	glm::vec3 center(0);
	float radius = 0;

	for (int i = 0; i < mesh->mNumVertices; i++) {
		Vertex vert;

		vert.position = glm::vec3(
			mesh->mVertices[i].x,
			mesh->mVertices[i].y,
			mesh->mVertices[i].z
		);

		vert.normal = glm::vec3(
			mesh->mNormals[i].x,
			mesh->mNormals[i].y,
			mesh->mNormals[i].z
		);

		if (mesh->HasTextureCoords(0)) {
			vert.texCoords = glm::vec2(
				mesh->mTextureCoords[0][i].x,
				mesh->mTextureCoords[0][i].y
			);
		}
		else
			vert.texCoords = glm::vec2(0);

		center += vert.position;

		vertices.push_back(vert);
	}

	// calculating center and radius of bounding sphere
	center /= mesh->mNumVertices;
	for (int i = 0; i < mesh->mNumVertices; i++) {
		glm::vec3 vert(
			mesh->mVertices[i].x,
			mesh->mVertices[i].y,
			mesh->mVertices[i].z
		);

		float dist = glm::distance(center, vert);
		if (dist > radius) radius = dist;
	}
	std::cout << mesh->mName.C_Str() << ": " << radius << std::endl;
	std::cout << center.x << ' ' << center.y << ' ' << center.z << std::endl;

	for (int i = 0; i < mesh->mNumFaces; i++) {
		aiFace face = mesh->mFaces[i];
		for (int j = 0; j < face.mNumIndices; j++) {
			indices.push_back(face.mIndices[j]);
		}
	}

	if (mesh->mMaterialIndex >= 0) {
		aiMaterial* mat = scene->mMaterials[mesh->mMaterialIndex];

		std::vector<aiTextureType> supportedTypes({ 
			aiTextureType_DIFFUSE, aiTextureType_SPECULAR 
		});

		for (auto &type : supportedTypes) {
			std::vector<Texture> textures = GetMaterialTextures(mat, type);

			material.textures.insert(
				material.textures.end(),
				textures.begin(),
				textures.end()
			);
		}
	}

	return Mesh(vertices, indices, material, center, radius);
}

std::vector<Texture> Model::GetMaterialTextures(aiMaterial* mat, aiTextureType type)
{
	std::vector<Texture> textures;

	if (mat->GetTextureCount(type) == 0) {
		Texture diffuseTexture;
		diffuseTexture.id = LoadTexture(".", "resources/textures/Checkerboard_pattern.jpg");
		diffuseTexture.type = "texture_diffuse";
		textures.push_back(diffuseTexture);

		Texture specularTexture;
		specularTexture.id = LoadTexture(".", "resources/textures/Checkerboard_pattern.jpg");
		specularTexture.type = "texture_specular";
		textures.push_back(specularTexture);
	}

	for (int j = 0; j < mat->GetTextureCount(type); j++) {
		aiString str;
		mat->GetTexture(type, j, &str);

		Texture texture;
		texture.id = LoadTexture(str.C_Str(), dir);

		if (type == aiTextureType_DIFFUSE) {
			texture.type = "texture_diffuse";
		}
		else if (type == aiTextureType_SPECULAR) {
			texture.type = "texture_specular";
		}

		textures.push_back(texture);
	}

	return textures;
}
