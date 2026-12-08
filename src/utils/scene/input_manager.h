#include <vector>
#include <GLFW/glfw3.h>
#include "input_controller.h"

class InputManager {
public:
	InputManager(GLFWwindow* window);
	~InputManager();

	void AddController(InputController* controller);
	void ClearControllers();
	void RemoveController(InputController* controller);

	void ProcessKey(int key, int action);
	void ProcessMouseMove(double xpos, double ypos);
	void ProcessMouseButton(int button, int action);
	void ProcessMouseScroll(double xOffset, double yOffset);
	void ProcessInput(float deltaTime);

	static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
	static void MouseMoveCallback(GLFWwindow* window, double xpos, double ypos);
	static void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
	static void MouseScrollCallback(GLFWwindow* window, double xoffset, double yoffset);

	bool KeyHeld(int key);
	bool MouseButtonHeld(int button);

	static InputManager* instance;
private:
	GLFWwindow* window;
	std::vector<InputController*> controllers;

	bool keys[GLFW_KEY_LAST + 1];
	bool buttons[GLFW_MOUSE_BUTTON_LAST + 1];
};