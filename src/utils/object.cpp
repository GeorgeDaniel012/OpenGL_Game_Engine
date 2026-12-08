#include <glm/gtc/matrix_transform.hpp>
#include "object.h"
#include <iostream>

Object::Object(Object* parent)
{
	this->parent = parent;
	position = glm::vec3(0);
	rotation = glm::vec3(0);
	scale = glm::vec3(1);
	shader = nullptr;
}

void Object::AddChild(Object* obj)
{
	children.push_back(obj);
}

void Object::RemoveChild(Object* obj)
{
	children.erase(
		std::remove(children.begin(), children.end(), obj), children.end()
	);
}

void Object::Update(const Frustum& frustum)
{
	ComputeModelMatrix();
	this->Draw(frustum);

	for (auto &child : children) {
		child->Update(frustum);
	}
}

void Object::ComputeModelMatrix()
{
	if (parent)
		modelMatrix = parent->GetModelMatrix() * GetLocalModelMatrix();
	else
		modelMatrix = GetLocalModelMatrix();
}

glm::mat4 Object::GetModelMatrix()
{
	return modelMatrix;
}

glm::mat4 Object::GetLocalModelMatrix()
{
	glm::mat4 modelMatrix = glm::mat4(1);
	modelMatrix = glm::translate(modelMatrix, position);
	modelMatrix = glm::rotate(modelMatrix, glm::radians(rotation.x), glm::vec3(1, 0, 0));
	modelMatrix = glm::rotate(modelMatrix, glm::radians(rotation.y), glm::vec3(0, 1, 0));
	modelMatrix = glm::rotate(modelMatrix, glm::radians(rotation.z), glm::vec3(0, 0, 1));
	modelMatrix = glm::scale(modelMatrix, scale);

	return modelMatrix;
}

void ModelObject::Draw(const Frustum& frustum)
{
	shader->Use();
	shader->SetUniform("modelMatrix", modelMatrix);

	model->Draw(shader, frustum, modelMatrix);
}