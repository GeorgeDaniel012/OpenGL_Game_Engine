#pragma once

#include <glm/vec3.hpp>
#include "mesh.h"

class Object {
public:
	glm::vec3 position, rotation, scale;
	Object* parent;
	Model mesh;
};