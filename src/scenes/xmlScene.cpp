#include <iostream>
#include <imgui/imgui.h>
#include <imgui/imgui_impl_opengl3.h>
#include <imgui/imgui_impl_glfw.h>
#include <glm/gtc/matrix_transform.hpp>
#include "xmlScene.h"
#include "../utils/utils.h"

void XMLScene::Init()
{
	glViewport(0, 0, 800, 600);
	//glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
}

void XMLScene::Render()
{
	glClearColor(clearColor.x, clearColor.y, clearColor.z, 1.f);
	glEnable(GL_DEPTH_TEST);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();

	glm::mat4 viewMatrix = camera.GetViewMatrix();
	glm::mat4 projMatrix = glm::perspective(glm::radians(45.f), 800.f / 600.f, 0.1f, 100.f);

	for (auto &shader : shaders) {
		shader.second->Use();
		shader.second->SetUniform("viewMatrix", viewMatrix);
		shader.second->SetUniform("projMatrix", projMatrix);

		shader.second->SetUniform("lightPos", lightPos);
		shader.second->SetUniform("lightColors", lightColors);
		// in case one vector is somehow bigger than the other
		shader.second->SetUniform("lightCount", (int)glm::min(lightPos.size(), lightColors.size()));
	}

	sceneRoot->Update();

	for (auto& guiWindow : guiWindows) {
		guiWindow->Render();
	}

	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

	glfwSwapBuffers(window);
}

void XMLScene::OnKeyPress(int key)
{
	if (key == GLFW_KEY_ESCAPE) {
		glfwSetWindowShouldClose(window, true);
	}
}

void XMLScene::OnKeyRelease(int key)
{
}

void XMLScene::OnMouseMove(double x, double y)
{
}

void XMLScene::OnMouseButtonPress(int button)
{
}

void XMLScene::OnMouseButtonRelease(int button)
{
}

void XMLScene::OnMouseScroll(double xOffset, double yOffset)
{
}

void XMLScene::ProcessInput(float deltaTime)
{
}

void XMLScene::Load(GLFWwindow* window)
{
	activeScene = this;

	pugi::xml_document doc;

	if (!doc.load_file(xmlPath, pugi::encoding_utf8)) {
		std::cout << "Failed to open scene" << std::endl;
	}

	pugi::xml_node sceneNode = doc.child("Scene");
	{
		const char* sceneName = sceneNode.attribute("name").value();

		std::string clearColorStr = sceneNode.attribute("clear-color").value();
		std::vector<std::string> clearColors = splitString(clearColorStr, ' ');
		if (clearColors.size() == 3) {
			clearColor = {
				strtod(clearColors[0].c_str(), nullptr),
				strtod(clearColors[1].c_str(), nullptr),
				strtod(clearColors[2].c_str(), nullptr)
			};
		}
		else {
			clearColor = { 1, 1, 1 };
			std::cout << "Invalid clear color" << std::endl;
		}
	}

	pugi::xml_node windowNode = sceneNode.child("Window");
	if (windowNode) {
		const char* windowName = windowNode.attribute("name").value();
		int windowWidth = windowNode.attribute("width").as_int();
		int windowHeight = windowNode.attribute("height").as_int();

		glfwSetWindowTitle(window, windowName);
		glfwSetWindowSize(window, windowWidth, windowHeight);
	}

	pugi::xml_node cameraNode = sceneNode.child("Camera");
	if (cameraNode) {
		std::string positionStr = cameraNode.attribute("position").value();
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
			position = { 1, 1, 1 };
			std::cout << "Invalid position for camera" << std::endl;
		}

		std::string rotationStr = cameraNode.attribute("rotation").value();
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
			rotation = { 1, 1, 1 };
			std::cout << "Invalid rotation for camera" << std::endl;
		}

		camera.SetPosition(position);
		camera.SetRotation(rotation);
	}

	sceneRoot = new SceneRoot();

	for (auto resourceNode : sceneNode.child("Resources").children()) {
		const char* resourceName = resourceNode.attribute("name").value();

		if (strcmp(resourceNode.name(), "Shader") == 0) {
			const char* vertPath = resourceNode.attribute("vert-path").value();
			const char* fragPath = resourceNode.attribute("frag-path").value();
			const char* geomPath = resourceNode.attribute("geom-path").value();

			shaders[resourceName] = new Shader(vertPath, fragPath, geomPath);
		}
		else {
			const char* modelPath = resourceNode.attribute("path").value();

			models[resourceName] = new Model(modelPath);
		}

		std::cout << "Added resource!" << std::endl;
	}

	AddDescendants(sceneRoot, sceneNode.child("Objects"));

	for (auto guiWindowNode : sceneNode.child("GUI").children("GUIWindow")) {
		const char* guiWindowName = guiWindowNode.attribute("name").value();

		const char* xPosStr = guiWindowNode.attribute("xPos").value();
		float xPos = strtof(xPosStr, nullptr);

		const char* yPosStr = guiWindowNode.attribute("yPos").value();
		float yPos = strtof(yPosStr, nullptr);
		
		const char* widthStr = guiWindowNode.attribute("width").value();
		float width = strtof(widthStr, nullptr);
		
		const char* heightStr = guiWindowNode.attribute("height").value();
		float height = strtof(heightStr, nullptr);

		GUIWindow* guiWindow = new GUIWindow(std::string(guiWindowName), xPos, yPos, width, height);
		guiWindow->AddDescendants(guiWindowNode);

		guiWindows.push_back(guiWindow);
	}

	Scene::Load(window);
}