#include <glm/gtc/matrix_transform.hpp>
#include "object.h"
#include <iostream>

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

void Object::StartRender()
{
	this->Draw();

	for (auto &child : children) {
		child->StartRender();
	}
}

void ModelObject::Draw()
{
	glm::mat4 modelMatrix = glm::mat4(1);
	modelMatrix = glm::translate(modelMatrix, position);
	modelMatrix = glm::rotate(modelMatrix, rotation.x, glm::vec3(1, 0, 0));
	modelMatrix = glm::rotate(modelMatrix, rotation.y, glm::vec3(0, 1, 0));
	modelMatrix = glm::rotate(modelMatrix, rotation.z, glm::vec3(0, 0, 1));
	modelMatrix = glm::scale(modelMatrix, scale);

	shader->Use();
	shader->SetUniform("modelMatrix", modelMatrix);

	model->Draw(shader);
}
