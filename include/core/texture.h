#pragma once

#include <glad/glad.h>
#include <string>
#include <iostream>

struct Texture {
	unsigned int id;
	std::string type;
	std::string path;
};

namespace texture {

# define TEXTURE_PATH_MACRO "assets/textures/"

	unsigned int create2D_RGB_Texture(std::string textureLocation);
	unsigned int TextureFromFile(const char* path, const std::string& directory, bool gamma = false);
}