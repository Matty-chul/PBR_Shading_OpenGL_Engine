#pragma once

#include <glad/glad.h>
#include <string>
#include <iostream>

namespace texture {

# define TEXTURE_PATH_MACRO "assets/textures/"

	unsigned int create2D_RGB_Texture(std::string textureLocation);
}