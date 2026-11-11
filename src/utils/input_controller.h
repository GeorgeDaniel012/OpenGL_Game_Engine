#pragma once

#include <GLFW/glfw3.h>

class InputController {
public:
	virtual void OnKeyPress(int key) = 0;
	virtual void OnKeyRelease(int key) = 0;
	virtual void OnMouseMove(int x, int y) = 0;
	virtual void OnMouseButtonPress(int button) = 0;
	virtual void OnMouseButtonRelease(int button) = 0;
	virtual void OnMouseScroll(int xOffset, int yOffset) = 0;
};