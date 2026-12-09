#pragma once

#include <unordered_map>
#include <string>
#include "input_controller.h"
#include "camera.h"
#include "../mesh.h"
#include "../object.h"
#include <pugixml/pugixml.hpp>
#include "../ui/ui_element.h"
#include "../window_properties.h"

class Scene : public InputController {
public:
	Scene()
	{
	}

	static Scene* activeScene;
	static float CalculateDeltaTime();

	void Load();
	void Unload();
	void AddDescendants(Object* parent, pugi::xml_node node);

	void SetInt(std::string var, int value);
	void SetFloat(std::string var, float value);
	void SetString(std::string var, std::string value);
	void SetBool(std::string var, bool value);

	void SetWindowSize(int width, int height);
	void SetWindowTitle(std::string title);

	void Run();
	virtual void Init() = 0;
	virtual void Render() = 0;

	WindowProperties wp;
	GLFWwindow* window;
	Camera camera;

	std::unordered_map<std::string, Model*> models;
	std::unordered_map<std::string, Shader*> shaders;
	std::vector<glm::vec3> lightPos, lightColors;
	Object* sceneRoot;
	std::vector<GUIWindow*> guiWindows;

	std::unordered_map<std::string, int> variablesInt;
	std::unordered_map<std::string, float> variablesFloat;
	std::unordered_map<std::string, std::string> variablesString;
	std::unordered_map<std::string, bool> variablesBool;
private:
	static float lastTime, deltaTime, fpsTimer, fpsCount;
};