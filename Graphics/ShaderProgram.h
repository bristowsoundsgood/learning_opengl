//
// Created by Joe on 26/11/2026.
//

#ifndef LEARNING_OPENGL_SHADER_H
#define LEARNING_OPENGL_SHADER_H

#include <glad/glad.h>

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

class ShaderProgram
{
public:
    // Shader program ID
    unsigned int ID;

    ShaderProgram(const char* vertexPath, const char* fragmentPath);
    void use();
    void setBoolUniform(const std::string& name, bool value) const;
    void setIntUniform(const std::string& name, int value) const;
    void setFloatUniform(const std::string& name, float value) const;
};


#endif //LEARNING_OPENGL_SHADER_H