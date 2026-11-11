#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include "input_controller.h"

class Camera : public InputController {
public:
	Camera();

	glm::mat4 GetViewMatrix();
	glm::vec3 GetDirection();
	void SetPosition(glm::vec3 position);
	void SetRotation(glm::vec3 rotation);
	void SetSpeed(float speed);
	
	void OnKeyPress(int key) override;
	void OnKeyRelease(int key) override;
	void OnMouseMove(int x, int y) override;
	void OnMouseButtonPress(int button) override;
	void OnMouseButtonRelease(int button) override;
	void OnMouseScroll(int xOffset, int yOffset) override;
private:
	glm::vec3 position, rotation;
	float speed = 10.f;
};