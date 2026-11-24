#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>
#include "scene.h"
#include "input_manager.h"

float Scene::lastTime = 0;
float Scene::deltaTime = 0;

float Scene::CalculateDeltaTime()
{
	float currentTime = glfwGetTime();
	deltaTime = currentTime - lastTime;
	lastTime = currentTime;
	return deltaTime;
}

void Scene::Load(GLFWwindow* window)
{
	this->window = window;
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
	this->window = nullptr;
	InputManager::instance->RemoveController(&this->camera);
	InputManager::instance->RemoveController(this);
}