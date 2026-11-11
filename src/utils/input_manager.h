#include <vector>
#include <GLFW/glfw3.h>
#include "input_controller.h"

class InputManager {
public:
	InputManager(GLFWwindow* window);

	void AddController(InputController* controller);

	void ProcessKey(int key, int action);
	void ProcessMouseButton(int button, int action);

	static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
	static void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);

	static InputManager* instance;
private:
	GLFWwindow* window;
	std::vector<InputController*> controllers;
};