#version 330 core

layout(location = 0) in vec3 pos;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec2 texCoords;

out vec3 worldPos;
out vec3 worldNormal;
out vec2 vertTexCoords;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projMatrix;

void main()
{
	worldPos = (modelMatrix * vec4(pos, 1)).xyz;
	worldNormal = normalize(mat3(modelMatrix) * normal);
	vertTexCoords = texCoords;
	gl_Position = projMatrix * viewMatrix * modelMatrix * vec4(pos, 1.0);
}