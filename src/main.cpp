#include <GLFW/glfw3.h>
#include <iostream>
#include <glm/vec4.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <pugixml/pugixml.hpp>
#include <filesystem>
#include "utils/shader.h"
#include "utils/scene/camera.h"
#include "utils/scene/input_controller.h"
#include "utils/scene/input_manager.h"
#include "utils/mesh.h"
#include "utils/scene/scene.h"
#include "utils/utils.h"

#include "scenes/xmlScene.h"

int main() {
	std::vector<XMLScene> scenes;

	std::string pathStr;
	std::string scenesDir = "resources/scenes/";
	for (const auto& entry : std::filesystem::directory_iterator(scenesDir)) {
		pathStr = entry.path().string();
		std::vector<std::string> split = splitString(pathStr, '.');

		if (split.size() >= 2 && split[split.size() - 1] == "xml") {
			scenes.push_back(XMLScene(pathStr));
		}
	}

	while (true) {
		int selection = -1;

		while (selection < 0 || selection > scenes.size()) {
			std::cout << "There are " << scenes.size() << " scenes available. ";
			std::cout << "Please select a scene by typing a number (1-" << scenes.size() << ")." << std::endl;
			std::cout << "To quit type 0." << std::endl;
			std::cout << "Selection: ";
			if (!(std::cin >> selection))
			{
				if (std::cin.eof())
					return 0;

				std::cin.clear();
				std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
				selection = -1;
			}

			if (selection < 0 || selection > scenes.size())
				std::cout << "\nInvalid option, please try again.\n\n";
		}

		if (selection == 0)
			break;
		else {
			scenes[selection - 1].Load();
			scenes[selection - 1].Run();
		}
	}

	//MainScene scene;
	//XMLScene scene("resources/scenes/scene1.xml");
	//scene.Load();
	//scene.Run();
}
