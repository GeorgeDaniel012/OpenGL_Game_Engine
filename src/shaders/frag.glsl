#version 330 core

in vec3 vertPos;
in vec2 vertTexCoords;
out vec4 color;

uniform sampler2D mat_texture_diffuse0;
uniform sampler2D mat_texture_diffuse1;
uniform sampler2D mat_texture_diffuse2;
uniform sampler2D mat_texture_specular0;
uniform sampler2D mat_texture_specular1;
uniform sampler2D mat_texture_specular2;

void main()
{
	//color = vec4(vertPos, 1);
	vec4 diffuseColor = texture(mat_texture_diffuse0, vertTexCoords);
	vec4 specularColor = texture(mat_texture_specular0, vertTexCoords);

	// no lighting for now
	color = diffuseColor;
}