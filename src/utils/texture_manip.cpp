#pragma once

#define STB_IMAGE_IMPLEMENTATION

#include <glad/glad.h>
#include <iostream>
#include <stb_image.h>
#include "texture_manip.h"

unsigned int LoadTexture(const char* path, const std::string dir)
{
	std::string file = dir + '/' + path;

	unsigned int textureId;
	glGenTextures(1, &textureId);

	int width, height, channels;
	unsigned char* data = stbi_load(file.c_str(), &width, &height, &channels, 0);
	if (data) {
		GLenum format;

		if (channels == 1)
			format = GL_RED;
		else if (channels == 2)
			format = GL_RG;
		else if (channels == 3)
			format = GL_RGB;
		else if (channels == 4)
			format = GL_RGBA;

		glBindTexture(GL_TEXTURE_2D, textureId);
		glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		stbi_image_free(data);
	}
	else {
		std::cout << "Failed to load texture " << path << std::endl;

		stbi_image_free(data);
	}

	return textureId;
}