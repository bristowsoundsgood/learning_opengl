#include <glad/glad.h>
#include "GLFW/glfw3.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <streambuf>
#include <string>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Graphics/ShaderProgram.h"
#include "Camera/Camera.h"
#include "Core/Window.h"
#include "Geometry/Cube.h"
#include "Graphics/Texture.h"

constexpr int WINDOW_WIDTH = 800;
constexpr int WINDOW_HEIGHT = 600;

glm::vec3 cameraPosition = glm::vec3(0.0f, 0.0f, 5.0f);
Camera camera(cameraPosition);

// Input tracking
float deltaTime = 0.0f;
double lastFrameTime = 0.0f;
double lastMouseX = (WINDOW_WIDTH) / 2.0;
double lastMouseY = (WINDOW_HEIGHT) / 2.0;
bool mouseHasEnteredWindow = false;

std::string loadShaderSource(const char* filename);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xPosition, double yPosition);
void scroll_callback(GLFWwindow* window, double xOffset, double yOffset);
void processInput(GLFWwindow* window);

int main()
{
    try
    {
        // ==== Window ====
        Window window {"Learning OpenGL", WINDOW_WIDTH, WINDOW_HEIGHT};
        window.setFrameBufferSizeCallback(framebuffer_size_callback);
        window.setCursorPosCallback(mouse_callback);
        window.setScrollCallback(scroll_callback);

        // ==== Shaders ====
        ShaderProgram shaderProgram("Shaders/vertex_core.glsl", "Shaders/fragment_core.glsl");

        // ==== Objects ====
        Cube cube {};

        glm::vec3 cubePositions[] = {
            // These positions set a uniform in the vertex shader
            glm::vec3( 0.0f,  0.0f,  -2.0f),
            glm::vec3( 2.0f,  0.2f, 0.0f),
        };

        glm::vec3 cubeColours[] = {
            // These colours set a uniform in the fragment shader
            glm::vec3(1.0f, 1.0f, 1.0f),
            glm::vec3(0.0f, 1.0f, 0.0f)
        };

        // ==== Textures ====
        // Texture containerTexture("containerTexture", "Resources/Textures/container.jpg", false);
        // Texture faceTexture("faceTexture", "Resources/Textures/awesomeface.png", true);
        // shaderProgram.use();
        // containerTexture.assignToShaderProgram(shaderProgram.ID, 0);
        // faceTexture.assignToShaderProgram(shaderProgram.ID, 1);

        // === Model, view, and projection matrices transform 3D coordinates into 2D framebuffer coordinates (with perspective, world position, etc).
        glm::mat4 modelMatrix {};
        glm::mat4 viewMatrix {};
        glm::mat4 projectionMatrix {};
        unsigned int modelMatrixLoc = glGetUniformLocation(shaderProgram.ID, "modelMatrix");
        unsigned int viewMatrixLoc = glGetUniformLocation(shaderProgram.ID, "viewMatrix");
        unsigned int projectionMatrixLoc = glGetUniformLocation(shaderProgram.ID, "projectionMatrix");

        // Rendering loop.
        while (!glfwWindowShouldClose(window.getWindow()))
        {
            processInput(window.getWindow());

            // Set background colour
            glClearColor(0.97f, 0.79f, 1.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            shaderProgram.use();
            // containerTexture.use();
            // faceTexture.use();

            // Draw each cube, setting its position/colour
            for (int i = 0; i < cubePositions->length(); i++)
            {
                glm::vec3 position = cubePositions[i];
                unsigned int positionLoc = glGetUniformLocation(shaderProgram.ID, "worldPosition");
                glUniform3fv(positionLoc, 1, glm::value_ptr(position));

                glm::vec3 colour = cubeColours[i];
                unsigned int colourLoc = glGetUniformLocation(shaderProgram.ID, "colour");
                glUniform3fv(colourLoc, 1, glm::value_ptr(colour));

                // World space
                float angle = 20.0f * i;
                modelMatrix = glm::mat4(1.0f);
                modelMatrix = glm::rotate(modelMatrix, glm::radians(angle), glm::vec3(0.0f, 0.0f, 1.0f));
                glUniformMatrix4fv(modelMatrixLoc, 1, GL_FALSE, glm::value_ptr(modelMatrix));

                // View space
                viewMatrix = glm::lookAt(
                    camera.getPosition(),
                    camera.getPosition() + camera.getFrontDirection(),
                    camera.getUpDirection()
                );
                glUniformMatrix4fv(viewMatrixLoc, 1, GL_FALSE, glm::value_ptr(viewMatrix));

                // View space (perspective)
                projectionMatrix = glm::perspective(glm::radians(camera.getFov()), 800.0f / 600.0f, 0.1f, 100.0f);
                glUniformMatrix4fv(projectionMatrixLoc, 1, GL_FALSE, glm::value_ptr(projectionMatrix));

                cube.render();
            }

            glfwSwapBuffers(window.getWindow());
            glfwPollEvents();
        }


        glDeleteProgram(shaderProgram.ID);

        /*
         * TODO:
         * - Cube object needs to delete buffer objects before glfwTerminate().
         * - It currently runs after return is called, because the instance is automatically cleaned up afterwards (falls out of scope).
         * - The plan is to have glfwTerminate called in the destructor of a Window class, which is instantiated before Cube (and is therefore cleaned up after Cube is cleaned up)
         */

        glfwTerminate();
        return 0;
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
        return -1;
    }
}

std::string loadShaderSource(const char* filename)
{
    std::ifstream file;
    std::stringstream buffer;

    std::string out = "";

    file.open(filename);

    if (file.is_open())
    {
        buffer << file.rdbuf();
        out = buffer.str();
    }

    else
    {
        std::cerr << "Could not open shader file: " << filename << std::endl;
    }

    file.close();

    return out;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xPosition, double yPosition)
{
    if (!mouseHasEnteredWindow)
    {
        lastMouseX = xPosition;
        lastMouseY = yPosition;
        mouseHasEnteredWindow = true;
    }

    float xOffset = static_cast<float>(xPosition - lastMouseX);
    float yOffset = static_cast<float>(lastMouseY - yPosition);

    lastMouseX = xPosition;
    lastMouseY = yPosition;

    camera.look(xOffset, yOffset);
}

void scroll_callback(GLFWwindow* window, double xOffset, double yOffset)
{
    camera.zoom(static_cast<float>(yOffset));
}

void processInput(GLFWwindow* window)
{
    const double currentTime = glfwGetTime();
    deltaTime = static_cast<float>(currentTime - lastFrameTime);
    lastFrameTime = currentTime;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    {
        camera.moveForward(deltaTime);
    }

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    {
        camera.moveBackward(deltaTime);
    }

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    {
        camera.moveRight(deltaTime);
    }

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        camera.moveLeft(deltaTime);
    }

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);
    }
}


