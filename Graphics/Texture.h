//
// Created by Joe Bristow on 31/12/2026.
//

#ifndef LEARNING_OPENGL_TEXTURE_H
#define LEARNING_OPENGL_TEXTURE_H

#include <iostream>
#include "../Resources/Textures/stb_image.h"

class Texture
{
public:
    Texture(const std::string& name, const std::string& path, bool flipVerticallyOnLoad);
    void assignToShaderProgram(unsigned int shaderProgramID, unsigned int textureUnitIndex);
    void use();
private:
    unsigned int _id;
    unsigned int _unitIndex;
    std::string _name;
    std::string _path;
};


#endif //LEARNING_OPENGL_TEXTURE_H
