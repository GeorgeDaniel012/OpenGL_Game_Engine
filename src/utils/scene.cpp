#include "scene.h"

float Scene::lastTime = 0;
float Scene::deltaTime = 0;

float Scene::CalculateDeltaTime()
{
	float currentTime = glfwGetTime();
	deltaTime = currentTime - lastTime;
	lastTime = currentTime;
	return deltaTime;
}