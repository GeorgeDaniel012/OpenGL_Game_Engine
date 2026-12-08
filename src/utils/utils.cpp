#include <sstream>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include "utils.h"

bool Sphere::IntersectsFrustum(const Frustum& frustum, const glm::mat4& modelMatrix) {
	glm::vec3 scale(
		glm::length(modelMatrix[0]),
		glm::length(modelMatrix[1]),
		glm::length(modelMatrix[2])
	);
	float maxScale = glm::max(glm::max(scale.x, scale.y), scale.z);

	float worldRadius = radius * maxScale * 0.5f;
	glm::vec3 worldCenter(modelMatrix * glm::vec4(center, 1.f));

	Plane planes[] = {
		frustum.near,
		frustum.far,
		frustum.top,
		frustum.bottom,
		frustum.left,
		frustum.right
	};

	for (auto& plane : planes) {
		float dist = glm::dot(plane.normal, worldCenter - plane.point);

		if (dist <= -worldRadius) return false;
	}

	return true;
}

std::vector<std::string> splitString(std::string str, char delim) {
	std::vector<std::string> strings;
	std::stringstream ss(str);
	std::string token;

	while (std::getline(ss, token, delim)) {
		strings.push_back(token);
	}

	return strings;
}

bool isNumber(std::string str)
{
	return false;
}
