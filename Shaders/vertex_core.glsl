#version 330 core
layout (location = 0) in vec3 _position;
layout (location = 1) in vec2 _textureCoordinate;

out vec3 colour;
out vec2 textureCoordinate;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;
uniform mat4 transformMatrix;

void main() {

    gl_Position = (transformMatrix * (projectionMatrix * (viewMatrix * (modelMatrix * vec4(_position, 1.0f)))));
    textureCoordinate = _textureCoordinate;
}



