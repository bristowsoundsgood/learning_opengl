//
// Created by Joe Bristow on 31/12/2026.
//

#ifndef LEARNING_OPENGL_CAMERA_H
#define LEARNING_OPENGL_CAMERA_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera
{
public:
    Camera(glm::vec3 position);

    void moveForward(float deltaTime);
    void moveBackward(float deltaTime);
    void moveRight(float deltaTime);
    void moveLeft(float deltaTime);

    void look(float xOffset, float yOffset);
    void zoom(float yOffset);

    glm::vec3 getPosition()         const { return _position; }
    glm::vec3 getFrontDirection()   const { return _frontDirection; }
    glm::vec3 getUpDirection()      const { return _upDirection; }
    float getFov()                  const { return _fov; }

private:
    glm::vec3 _position {};
    glm::vec3 _frontDirection = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 _rightDirection = glm::vec3(1.0f, 0.0f, 0.0f);
    glm::vec3 _upDirection = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::vec3 _worldUp = glm::vec3(0.0f, 1.0f, 0.0f);
    float _movementSpeed = 2.5f;

    float _yaw = -90.0f;
    float _pitch = 0.0f;
    float _lookSensitivity = 0.1f;

    float _fov = 45.0f;
};


#endif //LEARNING_OPENGL_CAMERA_H
