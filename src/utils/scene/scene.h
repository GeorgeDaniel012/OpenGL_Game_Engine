#pragma once

#include <unordered_map>
#include <string>
#include "input_controller.h"
#include "camera.h"
#include "../mesh.h"
#include "../object.h"
#include <pugixml/pugixml.hpp>
#include "../ui/uiElement.h"

class Scene : public InputController {
public:
	Scene()
	{
	}

	static float CalculateDeltaTime();

	void Load(GLFWwindow* window);
	void Unload();
	void AddDescendants(Object* parent, pugi::xml_node node);

	virtual void Init() = 0;
	virtual void Render() = 0;

	GLFWwindow* window;
	Camera camera;
	std::unordered_map<std::string, Model*> models;
	std::unordered_map<std::string, Shader*> shaders;
	std::vector<glm::vec3> lightPos, lightColors;
	Object* sceneRoot;
	std::vector<GUIWindow*> guiWindows;
private:
	static float lastTime, deltaTime;
};