//
// Created by Joe Bristow on 31/12/2026.
//

#include "Cube.h"
Cube::Cube()
{
    constexpr float vertices[] = {
        // === front square ===
        -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, // bottom-left
        -0.5f, 0.5f, 0.5f, 0.0f, 1.0f,   // top-left
        0.5f, -0.5f, 0.5f, 1.0f, 0.0f,    // bottom-right
        0.5f, 0.5f, 0.5f, 1.0f, 1.0f,      // top-right

        // === back square ===
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, // bottom-left
        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f,   // top-left
        0.5f, -0.5f, -0.5f, 1.0f, 0.0f,    // bottom-right
        0.5f, 0.5f, -0.5f, 1.0f, 1.0f,      // top-right

        // === left square ===
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, // bottom-left
        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f,   // top-left
        -0.5f, -0.5f, 0.5f, 1.0f, 0.0f,    // bottom-right
        -0.5f, 0.5f, 0.5f, 1.0f, 1.0f,      // top-right

        // === right square ===
        0.5f, -0.5f, -0.5f, 0.0f, 0.0f, // bottom-left
        0.5f, 0.5f, -0.5f, 0.0f, 1.0f,   // top-left
        0.5f, -0.5f, 0.5f, 1.0f, 0.0f,    // bottom-right
        0.5f, 0.5f, 0.5f, 1.0f, 1.0f,      // top-right

        // === top square ===
        -0.5f, 0.5f, 0.5f, 0.0f, 0.0f, // bottom-left
        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f,   // top-left
        0.5f, 0.5f, 0.5f, 1.0f, 0.0f,    // bottom-right
        0.5f, 0.5f, -0.5f, 1.0f, 1.0f,      // top-right

        // === bottom square ===
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, // bottom-left
        -0.5f, -0.5f, 0.5f, 0.0f, 1.0f,   // top-left
        0.5f, -0.5f, -0.5f, 1.0f, 0.0f,    // bottom-right
        0.5f, -0.5f, 0.5f, 1.0f, 1.0f,      // top-right
    };

    constexpr unsigned int indices[] = {
        // === front square ===
        0, 1, 2,
        1, 2, 3,
        // === back square ===
        4, 5, 6,
        5, 6, 7,
        // === left square ===
        8, 9, 10,
        9, 10, 11,
        // === right square ===
        12, 13, 14,
        13, 14, 15,
        // === top square ===
        16, 17, 18,
        17, 18, 19,
        // === bottom square ===
       20, 21, 22,
       21, 22, 23
    };

    glGenVertexArrays(1, &_VAO);
    glBindVertexArray(_VAO);

    glGenBuffers(1, &_VBO);
    glBindBuffer(GL_ARRAY_BUFFER, _VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof (vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);

    glGenBuffers(1, &_EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof (indices), indices, GL_STATIC_DRAW);
}

Cube::~Cube()
{
    glDeleteVertexArrays(1, &_VAO);
    glDeleteBuffers(1, &_VBO);
    glDeleteBuffers(1, &_EBO);
}

void Cube::render()
{
    glBindVertexArray(_VAO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _EBO);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, (void*)0);
}
