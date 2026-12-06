#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>
#include "scene.h"
#include "input_manager.h"
#include "../utils.h"
#include <iostream>

float Scene::lastTime = 0;
float Scene::deltaTime = 0;
Scene* Scene::activeScene = nullptr;

float Scene::CalculateDeltaTime()
{
	float currentTime = glfwGetTime();
	deltaTime = currentTime - lastTime;
	lastTime = currentTime;
	return deltaTime;
}

void Scene::Load(GLFWwindow* window)
{
	activeScene = this;
	this->window = window;
	camera.SetWindow(window);
	InputManager::instance->AddController(this);
	InputManager::instance->AddController(&this->camera);
	Init();

	while (!glfwWindowShouldClose(this->window))
	{
		Render();
		InputManager::instance->ProcessInput(CalculateDeltaTime());
		glfwPollEvents();
	}
}

void Scene::Unload()
{
	activeScene = nullptr;
	this->window = nullptr;
	InputManager::instance->RemoveController(&this->camera);
	InputManager::instance->RemoveController(this);
}

void Scene::AddDescendants(Object* parent, pugi::xml_node node)
{
	for (auto &child : node.children()) {
		Object* obj = nullptr;

		std::string positionStr = child.attribute("position").value();
		std::vector<std::string> coords = splitString(positionStr, ' ');
		glm::vec3 position;
		if (coords.size() == 3) {
			position = {
				strtod(coords[0].c_str(), nullptr),
				strtod(coords[1].c_str(), nullptr),
				strtod(coords[2].c_str(), nullptr)
			};
		}
		else {
			position = { 0, 0, 0 };
			std::cout << "Invalid position for object" << std::endl;
		}

		std::string rotationStr = child.attribute("rotation").value();
		std::vector<std::string> rotations = splitString(rotationStr, ' ');
		glm::vec3 rotation;
		if (rotations.size() == 3) {
			rotation = {
				strtod(rotations[0].c_str(), nullptr),
				strtod(rotations[1].c_str(), nullptr),
				strtod(rotations[2].c_str(), nullptr)
			};
		}
		else {
			rotation = { 0, 0, 0 };
			std::cout << "Invalid rotation for object" << std::endl;
		}

		std::string scaleStr = child.attribute("scale").value();
		std::vector<std::string> scales = splitString(scaleStr, ' ');
		glm::vec3 scale;
		if (scales.size() == 3) {
			scale = {
				strtod(scales[0].c_str(), nullptr),
				strtod(scales[1].c_str(), nullptr),
				strtod(scales[2].c_str(), nullptr)
			};
		}
		else {
			scale = { 1, 1, 1 };
			std::cout << "Invalid scale for object" << std::endl;
		}

		const char* shaderName = child.attribute("shader").value();
		Shader* shader = shaders[shaderName];

		if (strcmp(child.name(), "ModelObject") == 0) {
			std::string modelName = child.attribute("name").value();
			Model* model = models[modelName];

			obj = new ModelObject(model, position, rotation, scale, shader, parent);
		}
		else if (strcmp(child.name(), "Light") == 0) {
			std::string colorStr = child.attribute("color").value();
			std::vector<std::string> colors = splitString(colorStr, ' ');
			glm::vec3 color;
			if (colors.size() == 3) {
				color = {
					strtod(colors[0].c_str(), nullptr),
					strtod(colors[1].c_str(), nullptr),
					strtod(colors[2].c_str(), nullptr)
				};
			}
			else {
				color = { 1, 1, 1 };
				std::cout << "Invalid color for light" << std::endl;
			}

			obj = new Light(color, position, rotation, scale, shader, parent);
			lightPos.push_back(position);
			lightColors.push_back(color);
		}

		parent->AddChild(obj);
		std::cout << "Added object!" << std::endl;
		AddDescendants(obj, child);
	}
}

void Scene::SetInt(std::string var, int value)
{
	variablesInt[var] = value;
}

void Scene::SetFloat(std::string var, float value)
{
	variablesFloat[var] = value;
}

void Scene::SetString(std::string var, std::string value)
{
	variablesString[var] = value;
}

void Scene::SetBool(std::string var, bool value)
{
	variablesBool[var] = value;
}
