//
// Created by Joe Bristow on 31/12/2026.
//

#include "../Graphics/Texture.h"
#include "glad/glad.h"

Texture::Texture(const std::string& name, const std::string& path, bool flipVerticallyOnLoad)
{
    _name = name;
    _path = path;

    // Bind texture object in OpenGL context
    glGenTextures(1, &_id);
    glBindTexture(GL_TEXTURE_2D, _id);

    // Wrapping / filtering options
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    // Load texture image
    int width {}, height {}, nChannels {};

    if (flipVerticallyOnLoad)
    {
        stbi_set_flip_vertically_on_load(true);
    }

    unsigned char* data = stbi_load(path.c_str(), &width, &height, &nChannels, 0);
    const bool isPNG = path.ends_with(".png");

    if (data)
    {
        GLint format = isPNG ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cerr << "[TEXTURE]" << " - NAME = " << name << ": Failed to load." << std::endl;
    }

    stbi_image_free(data);
}

void Texture::assignToShaderProgram(unsigned int shaderProgramID, unsigned int textureUnitIndex)
{
    _unitIndex = textureUnitIndex;
    unsigned int textureUniformLoc = glGetUniformLocation(shaderProgramID, _name.c_str());
    glUniform1i(textureUniformLoc, _unitIndex);
}

void Texture::use()
{
    glActiveTexture(GL_TEXTURE0 + _unitIndex);
    glBindTexture(GL_TEXTURE_2D, _id);
}
