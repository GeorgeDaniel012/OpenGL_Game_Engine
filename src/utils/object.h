#pragma once

#include <glm/vec3.hpp>
#include "mesh.h"

class Object {
public:
	Object(Object* parent = nullptr) : parent(parent)
	{
	}

	Object(glm::vec3 position, glm::vec3 rotation, glm::vec3 scale, Shader* shader, Object* parent = nullptr) : 
		position(position), rotation(rotation), scale(scale), shader(shader), parent(parent)
	{
	}

	glm::vec3 position, rotation, scale;
	Shader* shader;

	Object* parent;
	std::vector<Object*> children;

	void AddChild(Object* obj);
	void RemoveChild(Object* obj);
	void StartRender();

	virtual void Draw() = 0;
};

class SceneRoot : public Object {
public:
	void Draw() override {}
};

class ModelObject : public Object {
public:
	ModelObject(Model* model, glm::vec3 position, glm::vec3 rotation, glm::vec3 scale, Shader* shader, Object* parent = nullptr) :
		Object(position, rotation, scale, shader, parent), model(model)
	{
	}

	Model* model;

	void Draw() override;
};

class Light : public Object {
public:
	Light(glm::vec3 color, glm::vec3 position, glm::vec3 rotation, glm::vec3 scale, Shader* shader, Object* parent = nullptr) :
		Object(position, rotation, scale, shader, parent), color(color)
	{
	}

	glm::vec3 color;

	void Draw() override {}
};