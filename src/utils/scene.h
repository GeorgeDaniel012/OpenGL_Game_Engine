#pragma once

#include <unordered_map>
#include <string>
#include "input_controller.h"
#include "camera.h"
#include "mesh.h"

class Scene : public InputController {
public:
	static float CalculateDeltaTime();

	void Load(GLFWwindow* window);
	void Unload();

	virtual void Init() = 0;
	virtual void Render() = 0;

	GLFWwindow* window;
	Camera camera;
	std::unordered_map<std::string, Model*> models;
	std::unordered_map<std::string, Shader*> shaders;
private:
	static float lastTime, deltaTime;
};