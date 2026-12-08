#include <algorithm>
#include "input_manager.h"

InputManager* InputManager::instance = nullptr;

InputManager::InputManager(GLFWwindow* window)
	: window(window)
{
	instance = this;

	glfwSetKeyCallback(window, KeyCallback);
	glfwSetCursorPosCallback(window, MouseMoveCallback);
	glfwSetMouseButtonCallback(window, MouseButtonCallback);
	glfwSetScrollCallback(window, MouseScrollCallback);
}

InputManager::~InputManager()
{
	if (instance == this) {
		instance = nullptr;
	}
}

void InputManager::AddController(InputController* controller)
{
	controllers.push_back(controller);
}

void InputManager::ClearControllers()
{
	controllers.clear();
}

void InputManager::RemoveController(InputController* controller)
{
	controllers.erase(
		std::remove(controllers.begin(), controllers.end(), controller), controllers.end()
	);
}

void InputManager::ProcessKey(int key, int action)
{
	if (!instance) return;

	if (action == GLFW_PRESS) {
		keys[key] = true;

		for (auto cont : controllers)
			cont->OnKeyPress(key);
	}
	else if (action == GLFW_RELEASE) {
		keys[key] = false;

		for (auto cont : controllers)
			cont->OnKeyRelease(key);
	}
}

void InputManager::ProcessMouseMove(double xpos, double ypos)
{
	for (auto cont : controllers)
		cont->OnMouseMove(xpos, ypos);
}

void InputManager::ProcessMouseButton(int button, int action)
{
	if (!instance) return;

	if (action == GLFW_PRESS) {
		buttons[button] = true;

		for (auto cont : controllers)
			cont->OnMouseButtonPress(button);
	}
	else if (action == GLFW_RELEASE) {
		buttons[button] = false;

		for (auto cont : controllers)
			cont->OnMouseButtonRelease(button);
	}
}

void InputManager::ProcessMouseScroll(double xOffset, double yOffset)
{
	for (auto cont : controllers)
		cont->OnMouseScroll(xOffset, yOffset);
}

void InputManager::ProcessInput(float deltaTime)
{
	for (auto cont : controllers)
		cont->ProcessInput(deltaTime);
}

void InputManager::KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	if (instance)
		instance->ProcessKey(key, action);
}

void InputManager::MouseMoveCallback(GLFWwindow* window, double xpos, double ypos)
{
	if (instance)
		instance->ProcessMouseMove(xpos, ypos);
}

void InputManager::MouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
{
	if (instance)
		instance->ProcessMouseButton(button, action);
}

void InputManager::MouseScrollCallback(GLFWwindow* window, double xoffset, double yoffset)
{
	if (instance)
		instance->ProcessMouseScroll(xoffset, yoffset);
}

bool InputManager::KeyHeld(int key)
{
	return keys[key];
}

bool InputManager::MouseButtonHeld(int button)
{
	return buttons[button];
}

