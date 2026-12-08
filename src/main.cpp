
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

#include <filesystem>

int main() {
	const char* windowName = "MG3D";
	int windowWidth = 800;
	int windowHeight = 600;

	//MainScene scene;
	XMLScene scene("resources/scenes/scene1.xml");
	scene.Load();
	scene.Run();

	XMLScene scene2("resources/scenes/scene2.xml");
	scene2.Load();
	scene2.Run();

	//scene.Unload();
}
