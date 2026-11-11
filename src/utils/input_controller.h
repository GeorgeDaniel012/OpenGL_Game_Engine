#pragma once

#include <GLFW/glfw3.h>

class InputController {
public:
	virtual void OnKeyPress(int key) = 0;
	virtual void OnKeyRelease(int key) = 0;
	virtual void OnMouseMove(double x, double y) = 0;
	virtual void OnMouseButtonPress(int button) = 0;
	virtual void OnMouseButtonRelease(int button) = 0;
	virtual void OnMouseScroll(double xOffset, double yOffset) = 0;
	virtual void ProcessInput(float deltaTime) = 0;
};