#include "object.h"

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

void ModelObject::Draw()
{
	model->Draw(shader);
}