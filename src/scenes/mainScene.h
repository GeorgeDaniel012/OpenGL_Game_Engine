#include <vector>
#include <glm/vec3.hpp>
#include "../utils/scene/scene.h"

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