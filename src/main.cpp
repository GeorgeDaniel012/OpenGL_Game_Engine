#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>
#include <glm/vec4.hpp>

class Application {
private:
	GLFWwindow* window;
	unsigned int VAO;
	unsigned int VBO;
	unsigned int EBO;
	unsigned int shaderProgram;
	void ProcessInput(GLFWwindow* window);
	std::string LoadShader(const char* shaderFile);
	void Init();
	void Render();
public:
	void Run();
};

void Application::ProcessInput(GLFWwindow* window) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, true);
	}
}

std::string Application::LoadShader(const char* shaderFile) {
	std::ifstream file(shaderFile);

	if (!file.is_open()) {
		std::cout << "Could not open file: " << shaderFile << std::endl;
		exit(-1);
	}

	std::stringstream buffer;
	buffer << file.rdbuf();

	return buffer.str();
};

void Application::Init() {
	GLfloat vertices[] = {
		-0.5f, -0.5f, 0.5f,
		0.5f, -0.5f, 0.5f,
		0.f, 0.5f, 0.5f,
		1.f, 0.5f, 0.5f, 
	};

	GLuint indices[] = {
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

	int success;
	char infoLog[512];

	std::string vertShaderSourceStr = LoadShader("./src/shaders/vert.glsl");
	const char* vertShaderSource = vertShaderSourceStr.c_str();
	unsigned int vertShader;
	vertShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertShader, 1, &vertShaderSource, NULL);
	glCompileShader(vertShader);

	glGetShaderiv(vertShader, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderInfoLog(vertShader, 512, NULL, infoLog);
		std::cout << "Could not compile vertex shader: " << std::endl;
		std::cout << infoLog << std::endl;
		exit(-1);
	}

	std::string fragShaderSourceStr = LoadShader("./src/shaders/frag.glsl");
	const char* fragShaderSource = fragShaderSourceStr.c_str();
	unsigned int fragShader;
	fragShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragShader, 1, &fragShaderSource, NULL);
	glCompileShader(fragShader);

	glGetShaderiv(fragShader, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderInfoLog(fragShader, 512, NULL, infoLog);
		std::cout << "Could not compile fragment shader: " << std::endl;
		std::cout << infoLog << std::endl;
		exit(-1);
	}

	shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vertShader);
	glAttachShader(shaderProgram, fragShader);
	glLinkProgram(shaderProgram);

	glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
	if (!success) {
		std::cout << "Could not link program" << std::endl;
		exit(-1);
	}

	glBindVertexArray(0);
}

void Application::Render() {
	ProcessInput(window);
	glfwPollEvents();

	glm::vec4 clearColor = { 0.5f, 0.5f, 0.5f, 1.f };
	glClearColor(clearColor.x, clearColor.y, clearColor.z, clearColor.w);
	glClear(GL_COLOR_BUFFER_BIT);

	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();

	{
		ImGui::Begin("imgui test");
		ImGui::Text("hello!!!");
		ImGui::End();
	}

	glUseProgram(shaderProgram);
	glBindVertexArray(VAO);
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

	glfwSwapBuffers(window);
}

void Application::Run() {
	glfwInit();

	window = glfwCreateWindow(800, 600, "MG3D", NULL, NULL);
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		exit(- 1);
	}
	glfwMakeContextCurrent(window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		exit(-1);
	}

	Init();

	glViewport(0, 0, 800, 600);

	ImGui::CreateContext();
	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init();

	while (!glfwWindowShouldClose(window))
	{
		Render();
	}

	glfwTerminate();
}

int main() {
	Application app;

	app.Run();
}