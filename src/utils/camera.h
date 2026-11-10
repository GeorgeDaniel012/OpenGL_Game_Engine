#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>

class Camera {
public:
	Camera();

	glm::mat4 GetViewMatrix();
	glm::vec3 GetDirection();
	void SetPosition(glm::vec3 position);
	void SetRotation(glm::vec3 rotation);
	void SetSpeed(float speed);
	void CameraInput(GLFWwindow* window, float deltaTime);
private:
	glm::vec3 position, rotation;
	float speed = 25.f;
};