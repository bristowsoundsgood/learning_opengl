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

#include "ShaderProgram.h"
#include "Resources/stb_image.h"

constexpr int WINDOW_WIDTH = 800;
constexpr int WINDOW_HEIGHT = 600;
float TEXTURE_MIX_SCALE = 0.2f;

glm::vec3 cameraPosition = glm::vec3(0.0f, 0.0f, 8.0f);
glm::vec3 cameraCentre = glm::vec3(0.0f, 0.0f, 0.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraRight = glm::vec3(1.0f, 0.0f, 0.0f);

float deltaTime = 0.0f;
float lastFrameTime = 0.0f;

float cameraYaw = -90.0f;
float cameraPitch = 0.0f;
float cameraFov = 45.0f;

bool mouseHasEnteredWindow = false;
float lastMouseX = static_cast<float>(WINDOW_WIDTH) / 2;
float lastMouseY = static_cast<float>(WINDOW_HEIGHT ) / 2;
constexpr float mouseSensitivity = 0.1f;

std::string loadShaderSource(const char* filename);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xPosition, double yPosition);
void scroll_callback(GLFWwindow* window, double xOffset, double yOffset);
void processInput(GLFWwindow* window);

int main()
{
    // Configure GLFW (library for easily creating a window).
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // Create a GLFW window.
    GLFWwindow* window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Learn OpenGL", NULL, NULL);

    if (window == nullptr)
    {
        std::cerr << "Failed to create GLFW window." << std::endl;
        glfwTerminate();
        return -1;
    }

    // Activate an OpenGL context. This is needed for OpenGL function pointers to have addresses.
    glfwMakeContextCurrent(window);

    // Initialise GLAD. Pass the function that loads the address of OpenGL function pointers.
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialise GLAD." << std::endl;
        return -1;
    }

    int frameBufferWidth, frameBufferHeight;
    glfwGetFramebufferSize(window, &frameBufferWidth, &frameBufferHeight);
    glViewport(0, 0, frameBufferWidth, frameBufferHeight);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    // Enable mouse capture & listening
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    // ==== shaders ====
    ShaderProgram shaderProgram("Shaders/vertex_core.glsl", "Shaders/fragment_core.glsl");

    constexpr float cubeVertices[] = {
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

    glm::vec3 cubePositions[] = {
        glm::vec3( 0.0f,  0.0f,  0.0f),
        glm::vec3( 2.0f,  5.0f, -15.0f),
        glm::vec3(-1.5f, -2.2f, -2.5f),
        glm::vec3(-3.8f, -2.0f, -12.3f),
        glm::vec3( 2.4f, -0.4f, -3.5f),
        glm::vec3(-1.7f,  3.0f, -7.5f),
        glm::vec3( 1.3f, -2.0f, -2.5f),
        glm::vec3( 1.5f,  2.0f, -2.5f),
        glm::vec3( 1.5f,  0.2f, -1.5f),
        glm::vec3(-1.3f,  1.0f, -1.5f)
    };

    // the same cubeVertices are used, but each vertex is transposed by the cubePosition
    // loop through the cube positions and set the offset uniform?

    // ==== loading triangle data into OpenGL ===
    unsigned int VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof (cubeVertices), cubeVertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);

    unsigned int EBO;
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof (indices), indices, GL_STATIC_DRAW);

    // ==== textures ====
    unsigned int textures[2];
    glGenTextures(2, textures);

    // Texture A wrapping and filtering options
    glBindTexture(GL_TEXTURE_2D, textures[0]);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    // Load and generate texture A
    int width;
    int height;
    int nChannels;

    unsigned char* data = stbi_load("Textures/container.jpg",
                                    &width, &height, &nChannels, 0);
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cerr << "Failed to load container texture." << std::endl;
    }

    stbi_image_free(data);

    // Texture B wrapping and filtering options
    glBindTexture(GL_TEXTURE_2D, textures[1]);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_set_flip_vertically_on_load(true);
    data = stbi_load("Textures/awesomeface.png", &width, &height,
                     &nChannels, 0);
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cerr << "Failed to load sunset texture." << std::endl;
    }

    stbi_image_free(data);

    // Set the correct index for each texture uniform
    shaderProgram.use();
    glUniform1i(glGetUniformLocation(shaderProgram.ID, "containerTexture"), 0);
    glUniform1i(glGetUniformLocation(shaderProgram.ID, "faceTexture"), 1);

    // ==== Use model, view, and projection matrices to transform 3D coords > 2D framebuffer coords
    glm::mat4 modelMatrix = glm::mat4(1.0f);
    modelMatrix = glm::rotate(modelMatrix, glm::radians(-55.0f), glm::vec3(1.0f, 0.0f, 0.0f));
    // Position all objects in the world a few steps away from the camera

    glm::mat4 viewMatrix = glm::lookAt(
        cameraPosition,
        cameraPosition + cameraFront,
        cameraUp
    );

    // Perpsective projection (distant objects appear further)
    glm::mat4 projectionMatrix = glm::perspective(glm::radians(cameraFov), 800.0f / 600.0f, 0.1f, 100.0f);

    unsigned int modelMatrixLoc = glGetUniformLocation(shaderProgram.ID, "modelMatrix");
    unsigned int viewMatrixLoc = glGetUniformLocation(shaderProgram.ID, "viewMatrix");
    unsigned int projectionMatrixLoc = glGetUniformLocation(shaderProgram.ID, "projectionMatrix");
    glUniformMatrix4fv(modelMatrixLoc, 1, GL_FALSE, glm::value_ptr(modelMatrix));
    glUniformMatrix4fv(viewMatrixLoc, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(projectionMatrixLoc, 1, GL_FALSE, glm::value_ptr(projectionMatrix));

    glm::mat4 transformMatrix = glm::mat4(1.0f);
    unsigned int transformMatrixLoc = glGetUniformLocation(shaderProgram.ID, "transformMatrix");
    glUniformMatrix4fv(transformMatrixLoc, 1, GL_FALSE, glm::value_ptr(transformMatrix));

    // Rendering loop.
    // This is where all rendering commands are executed (i.e., calculating pixel colours)
    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        // Set background colour
        glClearColor(0.97f, 0.79f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textures[0]);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, textures[1]);

        shaderProgram.use();
        glUniform1f(glGetUniformLocation(shaderProgram.ID, "scale"), TEXTURE_MIX_SCALE);

        glBindVertexArray(VAO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

        for (int i = 0; i < 10; i++)
        {
            float angle = 20.0f * i;

            glm::vec3 offsetPosition = cubePositions[i];
            modelMatrix = glm::mat4(1.0f);
            modelMatrix = glm::rotate(modelMatrix, glm::radians(angle), glm::vec3(0.0f, 0.0f, 1.0f));
            modelMatrix = glm::translate(modelMatrix, offsetPosition);
            glUniformMatrix4fv(modelMatrixLoc, 1, GL_FALSE, glm::value_ptr(modelMatrix));

            viewMatrix = glm::lookAt(
                cameraPosition,
                cameraPosition + cameraFront,
                cameraUp
            );
            glUniformMatrix4fv(viewMatrixLoc, 1, GL_FALSE, glm::value_ptr(viewMatrix));

            projectionMatrix = glm::perspective(glm::radians(cameraFov), 800.0f / 600.0f, 0.1f, 100.0f);
            glUniformMatrix4fv(projectionMatrixLoc, 1, GL_FALSE, glm::value_ptr(projectionMatrix));

            glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, (void*)0);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);

    glDeleteProgram(shaderProgram.ID);

    glfwTerminate();
    return 0;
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

    float xOffset = xPosition - lastMouseX;
    float yOffset = lastMouseY - yPosition;

    lastMouseX = xPosition;
    lastMouseY = yPosition;

    xOffset *= mouseSensitivity;
    yOffset *= mouseSensitivity;

    cameraYaw += xOffset;
    cameraPitch += yOffset;

    if (cameraPitch > 89.0f)
    {
        cameraPitch = 89.0f;
    }

    if (cameraPitch < -89.0f)
    {
        cameraPitch = -89.0f;
    }

    // Calculate new direction vector components, based on yaw and pitch
    glm::vec3 cameraDirection;
    cameraDirection.x = cos(glm::radians(cameraYaw)) * cos(glm::radians(cameraPitch));
    cameraDirection.y = sin(glm::radians(cameraPitch));
    cameraDirection.z = sin(glm::radians(cameraYaw)) * cos(glm::radians(cameraPitch));
    cameraFront = glm::normalize(cameraDirection);
}

void scroll_callback(GLFWwindow* window, double xOffset, double yOffset)
{
    cameraFov -= static_cast<float>(yOffset);

    if (cameraFov < 1.0f)
    {
        cameraFov = 1.0f;
    }

    if (cameraFov > 45.0f)
    {
        cameraFov = 45.0f;
    }
}

void processInput(GLFWwindow* window)
{
    const float currentTime = static_cast<float>(glfwGetTime());
    deltaTime = currentTime - lastFrameTime;
    lastFrameTime = currentTime;

    constexpr float distance = 2.5f;
    const float cameraSpeed = distance * deltaTime;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    {
        cameraPosition += cameraFront * cameraSpeed;
    }

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    {
        cameraPosition -= cameraFront * cameraSpeed;
    }

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    {
        cameraPosition += cameraRight * cameraSpeed;
    }

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        cameraPosition -= cameraRight * cameraSpeed;
    }

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);
    }

    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
    {
        std::cout << "Up pressed" << std::endl;
        TEXTURE_MIX_SCALE += 0.0001f;

        if (TEXTURE_MIX_SCALE >= 1.0f)
        {
            TEXTURE_MIX_SCALE = 1.0f;
        }
    }

    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
    {
        std::cout << "Down pressed" << std::endl;

        TEXTURE_MIX_SCALE -= 0.0001f;

        if (TEXTURE_MIX_SCALE < 0.0f)
        {
            TEXTURE_MIX_SCALE = 0.0f;
        }
    }
}


