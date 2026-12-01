#include "xmlScene.h"
#include <iostream>
#include "../utils/utils.h"

void XMLScene::Init()
{
}

void XMLScene::Render()
{
}

void XMLScene::OnKeyPress(int key)
{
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
	Scene::Load(window);

	pugi::xml_document doc;

	if (!doc.load_file(xmlPath, pugi::encoding_utf8)) {
		std::cout << "Failed to open scene" << std::endl;
	}

	pugi::xml_node windowProperties = doc.child("Scene").child("Window");
	if (windowProperties) {
		const char* windowName = windowProperties.attribute("name").value();
		int windowWidth = windowProperties.attribute("width").as_int();
		int windowHeight = windowProperties.attribute("height").as_int();

		glfwSetWindowTitle(window, windowName);
		glfwSetWindowSize(window, windowWidth, windowHeight);
	}

	pugi::xml_node cameraProperties = doc.child("Scene").child("Camera");
	if (cameraProperties) {
		std::string positionStr = cameraProperties.attribute("position").value();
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

		std::string rotationStr = cameraProperties.attribute("rotation").value();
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
	}

	sceneRoot = new SceneRoot();

	AddDescendants(sceneRoot, doc.child("Scene").child("Objects"));

	for (auto resource : doc.child("Scene").child("Resources").children()) {
		const char* resourceName = resource.attribute("name").value();

		if (strcmp(resource.name(), "Shader") == 0) {
			const char* vertPath = resource.attribute("vert-path").value();
			const char* fragPath = resource.attribute("frag-path").value();
			const char* geomPath = resource.attribute("geom-path").value();

			shaders[resourceName] = new Shader(vertPath, fragPath, geomPath);
		}
		else {
			const char* modelPath = resource.attribute("path").value();

			models[resourceName] = new Model(modelPath);
		}

		std::cout << "Added resource" << std::endl;
	}
}