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
#include "utils/camera.h"
#include "utils/input_controller.h"
#include "utils/input_manager.h"
#include "utils/mesh.h"
#include "utils/scene.h"

class MainScene : public Scene {
public:
	void OnKeyPress(int key) override;
	void OnKeyRelease(int key) override;
	void OnMouseMove(double x, double y) override;
	void OnMouseButtonPress(int button) override;
	void OnMouseButtonRelease(int button) override;
	void OnMouseScroll(double xOffset, double yOffset) override;
	void ProcessInput(float deltaTime) override;

	void Init() override;
	void Render() override;
private:
	int lightCount;
	std::vector<glm::vec3> lightPos;
	std::vector<glm::vec3> lightColors;
};

void MainScene::Init() {
	camera.SetPosition(glm::vec3(10.0f, 5.0f, 0.0f));
	camera.SetRotation(glm::vec3(0.0f, 0.0f, 0.0f));
	glViewport(0, 0, 800, 600);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	shaders["shader1"] = new Shader("src/shaders/vert.glsl", "src/shaders/frag.glsl");
	
	models["box"] = new Model("resources/box.obj");
	models["cone"] = new Model("resources/cone.obj");
	models["sphere"] = new Model("resources/sphere.obj");
	models["skull"] = new Model("resources/skull.obj");
	models["pony"] = new Model("resources/pony/Pony_cartoon.obj");

	{
		lightCount = 1;
		lightPos.push_back({
			7.0f, 5.0f, 0.0f
		});
		lightColors.push_back({
			0.1f, 0.9f, 0.2f
			//0.9f, 0.7f, 0.2f
		});
	}
}

void MainScene::Render() {
	glm::vec4 clearColor = { 0.1f, 0.2f, 0.3f, 1.f }; //0.9f, 0.5f, 0.2f, 1.f
	glClearColor(clearColor.x, clearColor.y, clearColor.z, clearColor.w);
	glEnable(GL_DEPTH_TEST);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();

	//{
	//	ImGui::Begin("imgui test");
	//	ImGui::Text("hello!!!");
	//	ImGui::End();
	//}

	glm::mat4 modelMatrix = glm::mat4(1);
	modelMatrix = glm::scale(modelMatrix, glm::vec3(0.01f));
	//modelMatrix = glm::rotate(modelMatrix, (float)glfwGetTime() * glm::radians(50.0f), glm::vec3(0.5f, 1.0f, 0.0f));
	//glm::mat4 viewMatrix = glm::translate(glm::mat4(1), glm::vec3(0.0f, 0.0f, -3.0f));
	//viewMatrix = glm::rotate(viewMatrix, glm::radians(-55.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	glm::mat4 viewMatrix = camera.GetViewMatrix();
	glm::mat4 projMatrix = glm::perspective(glm::radians(45.f), 800.f / 600.f, 0.1f, 100.f);

	shaders["shader1"]->Use();

	shaders["shader1"]->SetUniform("modelMatrix", modelMatrix);
	shaders["shader1"]->SetUniform("viewMatrix", viewMatrix);
	shaders["shader1"]->SetUniform("projMatrix", projMatrix);

	shaders["shader1"]->SetUniform("lightPos", lightPos);
	shaders["shader1"]->SetUniform("lightColors", lightColors);
	shaders["shader1"]->SetUniform("lightCount", (int)lightPos.size());

	//models["box"]->Draw(shaders["shader1"]);
	//models["cone"]->Draw(shaders["shader1"]);
	//models["skull"]->Draw(shaders["shader1"]);
	models["pony"]->Draw(shaders["shader1"]);

	modelMatrix = glm::translate(glm::mat4(1), lightPos[0]);
	shaders["shader1"]->SetUniform("modelMatrix", modelMatrix);
	models["sphere"]->Draw(shaders["shader1"]);

	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

	glfwSwapBuffers(window);
}

void MainScene::OnKeyPress(int key)
{
	if (key == GLFW_KEY_ESCAPE) {
		glfwSetWindowShouldClose(window, true);
	}
}

void MainScene::OnKeyRelease(int key)
{
}

void MainScene::OnMouseMove(double x, double y)
{
}

void MainScene::OnMouseButtonPress(int button)
{
}

void MainScene::OnMouseButtonRelease(int button)
{
}

void MainScene::OnMouseScroll(double xOffset, double yOffset)
{
}

void MainScene::ProcessInput(float deltaTime)
{
}

int main() {
	pugi::xml_document doc;

	glfwInit();

	GLFWwindow* window = glfwCreateWindow(800, 600, "MG3D", NULL, NULL);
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

	MainScene scene;
	scene.Load(window);
	scene.Unload();

	glfwTerminate();
}