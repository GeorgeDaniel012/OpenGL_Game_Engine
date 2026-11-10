#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include "camera.h"

Camera::Camera()
{
}

glm::mat4 Camera::GetViewMatrix()
{
	return glm::lookAt(
		position,
		position + GetDirection(),
		glm::vec3(0, 1, 0)
	);
}

glm::vec3 Camera::GetDirection()
{
	glm::vec3 direction;
	direction.x = cos(glm::radians(rotation.y)) * cos(glm::radians(rotation.x));
	direction.y = sin(glm::radians(rotation.x));
	direction.z = sin(glm::radians(rotation.y)) * cos(glm::radians(rotation.x));

	return glm::normalize(direction);
}

void Camera::SetPosition(glm::vec3 position)
{
	this->position = position;
}

void Camera::SetRotation(glm::vec3 rotation)
{
	this->rotation = rotation;
}

void Camera::SetSpeed(float speed)
{
	this->speed = speed;
}

void Camera::CameraInput(GLFWwindow* window, float deltaTime)
{
	float currSpeed = speed * deltaTime;

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		position += currSpeed * GetDirection();
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		position -= currSpeed * glm::normalize(glm::cross(GetDirection(), glm::vec3(0, 1, 0)));
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		position -= currSpeed * GetDirection();
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		position += currSpeed * glm::normalize(glm::cross(GetDirection(), glm::vec3(0, 1, 0)));
}