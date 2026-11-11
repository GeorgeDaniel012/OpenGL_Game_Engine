#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>
#include <glm/vec4.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "utils/shader.h"
#include "utils/camera.h"
#include "utils/input_controller.h"
#include "utils/input_manager.h"

class Scene : public InputController {
public:
	void OnKeyPress(int key) override;
	void OnKeyRelease(int key) override;
	void OnMouseMove(double x, double y) override;
	void OnMouseButtonPress(int button) override;
	void OnMouseButtonRelease(int button) override;
	void OnMouseScroll(double xOffset, double yOffset) override;

	void CalculateDeltaTime();
	void ProcessInput();
	void Init();
	void Render();

	GLFWwindow* window;
	Camera camera;
private:
	unsigned int VAO, VBO, EBO;
	std::unordered_map<std::string, Shader*> shaders;
	float lastTime, deltaTime;
};

void Scene::CalculateDeltaTime()
{
	float currentTime = glfwGetTime();
	deltaTime = currentTime - lastTime;
	lastTime = currentTime;
}

void Scene::ProcessInput() {
	//if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
	//	glfwSetWindowShouldClose(window, true);
	//}

	//camera.CameraInput(window, deltaTime);
}

void Scene::Init() {
	camera.SetPosition(glm::vec3(-3.0f, 0.0f, 0.0f));
	camera.SetRotation(glm::vec3(0.0f, 0.0f, -90.0f));
	glViewport(0, 0, 800, 600);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	float vertices[] = {
		-0.5f, -0.5f, -0.5f,
		 0.5f, -0.5f, -0.5f,
		 0.5f,  0.5f, -0.5f,
		 0.5f,  0.5f, -0.5f,
		-0.5f,  0.5f, -0.5f,
		-0.5f, -0.5f, -0.5f,

		-0.5f, -0.5f,  0.5f,
		 0.5f, -0.5f,  0.5f,
		 0.5f,  0.5f,  0.5f,
		 0.5f,  0.5f,  0.5f,
		-0.5f,  0.5f,  0.5f,
		-0.5f, -0.5f,  0.5f,

		-0.5f,  0.5f,  0.5f,
		-0.5f,  0.5f, -0.5f,
		-0.5f, -0.5f, -0.5f,
		-0.5f, -0.5f, -0.5f,
		-0.5f, -0.5f,  0.5f,
		-0.5f,  0.5f,  0.5f,

		 0.5f,  0.5f,  0.5f,
		 0.5f,  0.5f, -0.5f,
		 0.5f, -0.5f, -0.5f,
		 0.5f, -0.5f, -0.5f,
		 0.5f, -0.5f,  0.5f,
		 0.5f,  0.5f,  0.5f,

		-0.5f, -0.5f, -0.5f,
		 0.5f, -0.5f, -0.5f,
		 0.5f, -0.5f,  0.5f,
		 0.5f, -0.5f,  0.5f,
		-0.5f, -0.5f,  0.5f,
		-0.5f, -0.5f, -0.5f,

		-0.5f,  0.5f, -0.5f,
		 0.5f,  0.5f, -0.5f,
		 0.5f,  0.5f,  0.5f,
		 0.5f,  0.5f,  0.5f,
		-0.5f,  0.5f,  0.5f,
		-0.5f,  0.5f, -0.5f,
	};

	unsigned int indices[] = {
		0, 1, 2,
		1, 2, 3,
	};

	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glGenBuffers(1, &EBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	shaders["shader1"] = new Shader("src/shaders/vert.glsl", "src/shaders/frag.glsl");

	glBindVertexArray(0);
}

void Scene::Render() {
	glm::vec4 clearColor = { 0.5f, 0.5f, 0.5f, 1.f };
	glClearColor(clearColor.x, clearColor.y, clearColor.z, clearColor.w);
	glEnable(GL_DEPTH_TEST);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();

	{
		ImGui::Begin("imgui test");
		ImGui::Text("hello!!!");
		ImGui::End();
	}

	glm::mat4 modelMatrix = glm::mat4(1);
	modelMatrix = glm::rotate(modelMatrix, (float)glfwGetTime() * glm::radians(50.0f), glm::vec3(0.5f, 1.0f, 0.0f));
	//glm::mat4 viewMatrix = glm::translate(glm::mat4(1), glm::vec3(0.0f, 0.0f, -3.0f));
	//viewMatrix = glm::rotate(viewMatrix, glm::radians(-55.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	glm::mat4 viewMatrix = camera.GetViewMatrix();
	glm::mat4 projMatrix = glm::perspective(glm::radians(45.f), 800.f / 600.f, 0.1f, 100.f);

	//glUseProgram(shaders["shader1"]->programId);
	shaders["shader1"]->Use();

	shaders["shader1"]->SetUniform("modelMatrix", modelMatrix);
	shaders["shader1"]->SetUniform("viewMatrix", viewMatrix);
	shaders["shader1"]->SetUniform("projMatrix", projMatrix);

	glBindVertexArray(VAO);
	glDrawArrays(GL_TRIANGLES, 0, 36);

	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

	glfwSwapBuffers(window);
}

void Scene::OnKeyPress(int key)
{
	if (key == GLFW_KEY_ESCAPE) {
		glfwSetWindowShouldClose(window, true);
	}
}

void Scene::OnKeyRelease(int key)
{
}

void Scene::OnMouseMove(double x, double y)
{
}

void Scene::OnMouseButtonPress(int button)
{
}

void Scene::OnMouseButtonRelease(int button)
{
}

void Scene::OnMouseScroll(double xOffset, double yOffset)
{
}

int main() {
	Scene scene;

	glfwInit();

	scene.window = glfwCreateWindow(800, 600, "MG3D", NULL, NULL);
	if (scene.window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		exit(-1);
	}
	glfwMakeContextCurrent(scene.window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		exit(-1);
	}

	InputManager inputManager(scene.window);
	inputManager.AddController(&scene);
	inputManager.AddController(&scene.camera);
	scene.Init();

	ImGui::CreateContext();
	ImGui_ImplGlfw_InitForOpenGL(scene.window, true);
	ImGui_ImplOpenGL3_Init();

	while (!glfwWindowShouldClose(scene.window))
	{
		scene.CalculateDeltaTime();
		scene.Render();
		glfwPollEvents();
		scene.ProcessInput();
	}

	glfwTerminate();
}