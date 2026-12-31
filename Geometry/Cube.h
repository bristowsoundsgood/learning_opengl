//
// Created by Joe Bristow on 31/12/2026.
//

#ifndef LEARNING_OPENGL_CUBE_H
#define LEARNING_OPENGL_CUBE_H

#include "glad/glad.h"
#include "glm/vec3.hpp"

class Cube
{
public:
    Cube();
    ~Cube();
    void render();
private:
    unsigned int _VAO;
    unsigned int _VBO;
    unsigned int _EBO;
};


#endif //LEARNING_OPENGL_CUBE_H
