//
// Created by Joe Bristow on 31/12/2026.
//

#include "Camera.h"

#include <iostream>

Camera::Camera(glm::vec3 position)
{
    _position = position;
}

void Camera::moveForward(float deltaTime)
{
    const float distance = _movementSpeed * deltaTime;
    _position += _frontDirection * distance;
}

void Camera::moveBackward(float deltaTime)
{
    const float distance = _movementSpeed * deltaTime;
    _position -= _frontDirection * distance;
}

void Camera::moveLeft(float deltaTime)
{
    const float distance = _movementSpeed * deltaTime;
    _position -= _rightDirection * distance;
}

void Camera::moveRight(float deltaTime)
{
    const float distance = _movementSpeed * deltaTime;
    _position += _rightDirection * distance;
}

void Camera::look(float xOffset, float yOffset)
{
    xOffset *= _lookSensitivity;
    yOffset *= _lookSensitivity;

    _yaw += xOffset;
    _pitch += yOffset;

    if (_pitch > 89.0f)
    {
        _pitch = 89.0f;
    }

    if (_pitch < -89.0f)
    {
        _pitch = -89.0f;
    }

    // Calculate new front direction, based on yaw and pitch
    glm::vec3 newFrontDir;
    newFrontDir.x = cos(glm::radians(_yaw)) * cos(glm::radians(_pitch));
    newFrontDir.y = sin(glm::radians(_pitch));
    newFrontDir.z = sin(glm::radians(_yaw)) * cos(glm::radians(_pitch));
    _frontDirection = glm::normalize(newFrontDir);

    // Update right and up directions to reflect the camera's new bearing
    _rightDirection = glm::normalize(glm::cross(_frontDirection, _worldUp));
    _upDirection = glm::normalize(glm::cross(_rightDirection, _frontDirection));
}

void Camera::zoom(float yOffset)
{
    _fov -= yOffset;

    if (_fov < 1.0f)
    {
        _fov = 1.0f;
    }

    if (_fov > 90.0f)
    {
        _fov = 90.0f;
    }
}
