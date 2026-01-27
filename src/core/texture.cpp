#include <core/texture.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stbloader/stb_image.h>



unsigned int texture::create2D_RGB_Texture(std::string textureLocation) {
	unsigned int texture;
	textureLocation.insert(0, TEXTURE_PATH_MACRO);
	//std::cout << textureLocation;
	const char* textureLocationReference = textureLocation.c_str();

	int width, height, nrChannels;
	unsigned char* data = stbi_load(textureLocationReference, &width, &height, &nrChannels, 0);

	if (data) {

		glGenTextures(1, &texture);
		glBindTexture(GL_TEXTURE_2D, texture);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);


		if (nrChannels == 3) {
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
		}

		if (nrChannels == 4) {
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);

		}
		
		glGenerateMipmap(GL_TEXTURE_2D);
		stbi_image_free(data);
		//glBindTexture(GL_TEXTURE_2D, 0);
	}
	else {
		std::cerr << "ERROR::TEXTURE:: Couldn't load 2D texture at  " << textureLocation << std::endl;

		return 0;
	}
	std::cout << "Texture "<<textureLocation<< " generated successfully."<<std::endl;
	
	return texture;
	
}

unsigned int texture::TextureFromFile(const char* path, const std::string& directory, bool gamma)
{
	std::string filename = std::string(path);
	filename = directory + '/' + filename;


	const char* textureLocationReference = filename.c_str();

	int width, height, nrComponents;
	unsigned char* data = stbi_load(textureLocationReference, &width, &height, &nrComponents, 0);

	unsigned int textureID;
	glGenTextures(1, &textureID);

	if (data)
	{
		GLenum format;
		if (nrComponents == 1)
			format = GL_RED;
		else if (nrComponents == 3)
			format = GL_RGB;
		else if (nrComponents == 4)
			format = GL_RGBA;

		glBindTexture(GL_TEXTURE_2D, textureID);
		glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		stbi_image_free(data);
	}
	else
	{
		std::cout << "Texture failed to load at path: " << path << std::endl;
		stbi_image_free(data);
	}

	return textureID;
}
