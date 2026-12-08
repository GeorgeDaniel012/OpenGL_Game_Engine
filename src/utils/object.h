#pragma once

#include <glm/vec3.hpp>
#include "mesh.h"
#include <iostream>

class Object {
public:
	Object(Object* parent = nullptr);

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

	void Update(const Frustum& frustum);
	void ComputeModelMatrix();
	glm::mat4 GetModelMatrix();
	glm::mat4 GetLocalModelMatrix();

	virtual void Draw(const Frustum& frustum) = 0;
protected:
	glm::mat4 modelMatrix = glm::mat4(1);
};

class SceneRoot : public Object {
public:
	SceneRoot() : Object()
	{
	}

	void Draw(const Frustum& frustum) override {}
};

class ModelObject : public Object {
public:
	ModelObject(Model* model, glm::vec3 position, glm::vec3 rotation, glm::vec3 scale, Shader* shader, Object* parent = nullptr) :
		Object(position, rotation, scale, shader, parent), model(model)
	{
	}

	Model* model;

	void Draw(const Frustum& frustum) override;
};

class Light : public Object {
public:
	Light(glm::vec3 color, glm::vec3 position, glm::vec3 rotation, glm::vec3 scale, Shader* shader, Object* parent = nullptr) :
		Object(position, rotation, scale, shader, parent), color(color)
	{
	}

	glm::vec3 color;

	void Draw(const Frustum& frustum) override {}
};