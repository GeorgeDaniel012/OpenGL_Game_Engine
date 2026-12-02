#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>
#include <glm/vec4.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <pugixml/pugixml.hpp>
#include "utils/shader.h"
#include "utils/scene/camera.h"
#include "utils/scene/input_controller.h"
#include "utils/scene/input_manager.h"
#include "utils/mesh.h"
#include "utils/scene/scene.h"

#include "scenes/mainScene.h"
#include "scenes/xmlScene.h"

int main() {
	const char* windowName = "MG3D";
	int windowWidth = 800;
	int windowHeight = 600;

	glfwInit();

	GLFWwindow* window = glfwCreateWindow(windowWidth, windowHeight, windowName, NULL, NULL);
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		exit(-1);
	}
	glfwMakeContextCurrent(window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		exit(-1);
	}
	InputManager inputManager(window);

	ImGui::CreateContext();
	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init();

	//MainScene scene;
	XMLScene scene("resources/scenes/scene1.xml");
	scene.Load(window);
	scene.Unload();

	glfwTerminate();
}
