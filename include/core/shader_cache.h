#pragma once

#include <core/shaders.h>
#include <string>
#include <map>

class ShaderCache {
public:
	static std::map <std::string, shaderProgram> OtherPrograms;
	ShaderCache();
};
