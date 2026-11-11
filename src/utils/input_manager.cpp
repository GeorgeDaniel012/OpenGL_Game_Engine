#include "input_manager.h"

InputManager* InputManager::instance = nullptr;

InputManager::InputManager(GLFWwindow* window)
	: window(window)
{
	instance = this;

	glfwSetKeyCallback(window, KeyCallback);
	glfwSetMouseButtonCallback(window, MouseButtonCallback);
}

void InputManager::AddController(InputController* controller)
{
	controllers.push_back(controller);
}

void InputManager::ProcessKey(int key, int action)
{
	if (!instance) return;

	if (action == GLFW_PRESS) {
		for (auto cont : controllers)
			cont->OnKeyPress(key);
	}
	else if (action == GLFW_RELEASE) {
		for (auto cont : controllers)
			cont->OnKeyRelease(key);
	}
}

void InputManager::ProcessMouseButton(int button, int action)
{
	if (!instance) return;

	if (action == GLFW_PRESS) {
		for (auto cont : controllers)
			cont->OnMouseButtonPress(button);
	}
	else if (action == GLFW_RELEASE) {
		for (auto cont : controllers)
			cont->OnMouseButtonRelease(button);
	}
}

void InputManager::KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	if (instance)
		instance->ProcessKey(key, action);
}

void InputManager::MouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
{
	if (instance)
		instance->ProcessMouseButton(button, action);
}

