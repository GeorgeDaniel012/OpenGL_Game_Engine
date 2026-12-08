#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include "camera.h"
#include "input_manager.h"
#include <imgui/imgui.h>
#include "../utils.h"

Camera::Camera(GLFWwindow* window)
{
	this->window = window;
	SetPosition(glm::vec3(0.0f, 0.0f, 0.0f));
	SetRotation(glm::vec3(0.0f, 0.0f, -90.0f));
}

Camera::Camera(GLFWwindow* window, glm::vec3 position, glm::vec3 rotation)
{
	this->window = window;
	SetPosition(position);
	SetRotation(rotation);
}

glm::mat4 Camera::GetViewMatrix()
{
	return glm::lookAt(
		position,
		position + GetFrontVector(),
		glm::vec3(0, 1, 0)
	);
}

glm::vec3 Camera::GetFrontVector()
{
	glm::vec3 direction;
	direction.x = cos(glm::radians(rotation.y)) * cos(glm::radians(rotation.x));
	direction.y = sin(glm::radians(rotation.x));
	direction.z = sin(glm::radians(rotation.y)) * cos(glm::radians(rotation.x));

	return glm::normalize(direction);
}

glm::vec3 Camera::GetRightVector()
{
	return glm::normalize(glm::cross(glm::vec3(0, 1, 0), GetFrontVector()));
}

glm::vec3 Camera::GetUpVector()
{
	return glm::normalize(glm::cross(GetFrontVector(), GetRightVector()));
}

const Frustum Camera::GetCameraFrustum(float aspectRatio)
{
	float zNear = 0.1f;
	float zFar = 100.f;

	Frustum frustum;
	float halfVSide = zFar * tanf(glm::radians(45.f));
	float halfHSide = halfVSide * aspectRatio;
	glm::vec3 frontMultNear = zNear * GetFrontVector();
	glm::vec3 frontMultFar = zFar * GetFrontVector();

	frustum.near = { position + frontMultNear, glm::normalize(GetFrontVector()) };
	frustum.far = { position + frontMultFar, glm::normalize(-GetFrontVector()) };

	frustum.left = { position, -glm::normalize(glm::cross(GetUpVector(), frontMultFar + GetRightVector() * halfHSide)) };
	frustum.right = { position, -glm::normalize(glm::cross(frontMultFar - GetRightVector() * halfHSide, GetUpVector())) };

	frustum.top = { position, -glm::normalize(glm::cross(GetRightVector(), frontMultFar - GetUpVector() * halfVSide)) };
	frustum.bottom = { position, -glm::normalize(glm::cross(frontMultFar + GetUpVector() * halfVSide, GetRightVector())) };

	return frustum;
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

void Camera::SetWindow(GLFWwindow*& window)
{
	this->window = window;
}

void Camera::OnKeyPress(int key)
{
}

void Camera::OnKeyRelease(int key)
{
}

void Camera::OnMouseMove(double x, double y)
{
	if (!canBeRotated) return;

	if (firstMouse) {
		lastX = x;
		lastY = y;
		firstMouse = false;
	}

	float deltaX = x - lastX;
	float deltaY = y - lastY;
	lastX = x;
	lastY = y;

	rotation.x -= deltaY * sensitivity;
	rotation.y += deltaX * sensitivity;

	if (rotation.x > 89.f)
		rotation.x = 89.f;
	if (rotation.x < -89.f)
		rotation.x = -89.f;
}

void Camera::OnMouseButtonPress(int button)
{
	if (ImGui::GetIO().WantCaptureMouse) return;

	if (button == GLFW_MOUSE_BUTTON_2) {
		canBeRotated = true;
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	}
}

void Camera::OnMouseButtonRelease(int button)
{
	if (button == GLFW_MOUSE_BUTTON_2) {
		canBeRotated = false;
		firstMouse = true;
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
	}
}

void Camera::OnMouseScroll(double xOffset, double yOffset)
{
}

void Camera::ProcessInput(float deltaTime)
{
	if (ImGui::GetIO().WantCaptureKeyboard) return;

	float currSpeed = speed * deltaTime;

	if (InputManager::instance->KeyHeld(GLFW_KEY_W))
		position += currSpeed * GetFrontVector();
	if (InputManager::instance->KeyHeld(GLFW_KEY_A))
		position -= currSpeed * glm::normalize(glm::cross(GetFrontVector(), glm::vec3(0, 1, 0)));
	if (InputManager::instance->KeyHeld(GLFW_KEY_S))
		position -= currSpeed * GetFrontVector();
	if (InputManager::instance->KeyHeld(GLFW_KEY_D))
		position += currSpeed * glm::normalize(glm::cross(GetFrontVector(), glm::vec3(0, 1, 0)));
	if (InputManager::instance->KeyHeld(GLFW_KEY_Q))
		//position -= currSpeed * glm::vec3(0, 1, 0);
		position -= currSpeed * GetUpVector();
	if (InputManager::instance->KeyHeld(GLFW_KEY_E))
		//position += currSpeed * glm::vec3(0, 1, 0);
		position += currSpeed * GetUpVector();
}
