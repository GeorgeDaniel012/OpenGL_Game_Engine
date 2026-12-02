#include "../utils/scene/scene.h"

class XMLScene : public Scene {
public:
	XMLScene(const char* xmlPath) : xmlPath(xmlPath)
	{
	}

	void OnKeyPress(int key) override;
	void OnKeyRelease(int key) override;
	void OnMouseMove(double x, double y) override;
	void OnMouseButtonPress(int button) override;
	void OnMouseButtonRelease(int button) override;
	void OnMouseScroll(double xOffset, double yOffset) override;
	void ProcessInput(float deltaTime) override;

	void Init() override;
	void Render() override;
	void Load(GLFWwindow* window);
private:
	const char* xmlPath;
	const char* sceneName;
	glm::vec3 clearColor;
};