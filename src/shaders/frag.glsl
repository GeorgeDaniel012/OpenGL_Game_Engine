#version 330 core

#define MAX_LIGHTS 128

in vec3 worldPos;
in vec3 worldNormal;
in vec2 vertTexCoords;
out vec4 color;

uniform vec3 eyePos;

uniform sampler2D mat_texture_diffuse0;
uniform sampler2D mat_texture_diffuse1;
uniform sampler2D mat_texture_diffuse2;
uniform sampler2D mat_texture_specular0;
uniform sampler2D mat_texture_specular1;
uniform sampler2D mat_texture_specular2;

uniform int lightCount;
uniform vec3 lightPos[MAX_LIGHTS];
uniform vec3 lightColors[MAX_LIGHTS];

vec3 PhongIllumination(vec3 lightPos, vec3 diffuseColor, vec3 specularColor)
{
	vec3 N = normalize(worldNormal);
	vec3 L = normalize(lightPos - worldPos);
	vec3 V = normalize(eyePos - worldPos);
	vec3 R = reflect(-L, N);

	vec3 diffuse = diffuseColor * max(dot(N, L), 0);

	int isLit = dot(N, L) > 0 ? 1 : 0;
	vec3 specular = isLit * specularColor * pow(max(dot(V, R), 0), 0.5f);

	return diffuse + specular;
}

float DistanceAttenuation(vec3 lightPos, vec3 pointPos)
{
	float dist = distance(lightPos, pointPos);
	return 1 / (0.025f * dist * dist + 1);
}

vec3 LightSourcesIllumination(vec3 diffuseColor, vec3 specularColor)
{
	vec3 totalIllumination = vec3(0);

	for (int i = 0; i < lightCount; i++) {
		vec3 lightIllumination = PhongIllumination(lightPos[i], diffuseColor, specularColor);
		float attenuation = DistanceAttenuation(lightPos[i], worldPos);

		totalIllumination += lightIllumination * attenuation * lightColors[i];
	}

	return totalIllumination;
}

void main()
{
	vec4 diffuseColor = texture(mat_texture_diffuse0, vertTexCoords);
	vec4 specularColor = texture(mat_texture_specular0, vertTexCoords);
	vec3 ambientColor = 0.2f * diffuseColor.rgb;

	vec3 illumination = LightSourcesIllumination(diffuseColor.rgb, specularColor.rgb) + ambientColor;

	color = vec4(illumination, diffuseColor.a);
}