#version 330 core
layout (location = 0) in vec3 _position;

uniform vec3 worldPosition;
uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

void main() {

    gl_Position = modelMatrix * vec4(_position, 1.0f);
    gl_Position += vec4(worldPosition, 0.0f);
    gl_Position = viewMatrix * gl_Position;
    gl_Position = projectionMatrix * gl_Position;
}



