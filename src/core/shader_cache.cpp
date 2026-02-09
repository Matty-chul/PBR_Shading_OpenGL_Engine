#include<core/shader_cache.h>

ShaderCache::ShaderCache() {
    {
        shaderProgram DefaultProgram("Default");
        DefaultProgram.createShaders("Default.VS.glsl", "Default.FS.glsl");
        OtherPrograms["Default"] = DefaultProgram;
    }

    {
        shaderProgram BasicProgram("Basic");
        BasicProgram.createShaders("BasicShader.VS.glsl", "BasicShader.FS.glsl");
        OtherPrograms["Basic"] = BasicProgram;
    }

    {
        shaderProgram GeometryProgram("Geometry");
        GeometryProgram.createShaders("GeometryDemonstration.VS.glsl", "GeometryDemonstration.FS.glsl", "GeometryDemonstration.GS.glsl");
        OtherPrograms["Geometry"] = GeometryProgram;
    }

    {
        shaderProgram TextureProgram("Texture");
        TextureProgram.createShaders("TextureShader.VS.glsl", "TextureShader.FS.glsl");
        OtherPrograms["Texture"] = TextureProgram;
    }
}

std::map<std::string, shaderProgram> ShaderCache::OtherPrograms;