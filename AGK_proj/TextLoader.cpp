#include "TextLoader.h"
#include <GL/glew.h>
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

bool LoadMipMapFromFile(const char* filePath) {
	int width, height, nchan;
	unsigned char* dt;
	dt = stbi_load(filePath, &width, &height, &nchan, 0);
	if (!dt) return false;
	//if (nchan != 3) { std::cout << nchan; stbi_image_free(dt); return false; }

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, dt);

	glGenerateMipmap(GL_TEXTURE_2D);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	return true;
}