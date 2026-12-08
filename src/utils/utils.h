#pragma once

#include <vector>
#include <string>
#include <glm/vec3.hpp>

struct Plane {
	glm::vec3 point, normal;
};

struct Frustum {
	Plane near, far;
	Plane top, bottom;
	Plane left, right;
};

struct Sphere {
	bool IntersectsFrustum(const Frustum& frustum, const glm::mat4& modelMatrix);

	glm::vec3 center;
	float radius;
};

std::vector<std::string> splitString(std::string str, char delim);

bool isNumber(std::string str);