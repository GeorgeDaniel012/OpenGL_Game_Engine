#version 330 core

in vec3 vertPos;
out vec4 color;

void main()
{
	color = vec4(vertPos, 1);
}