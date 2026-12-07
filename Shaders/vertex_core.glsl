#version 330 core
layout (location = 0) in vec3 _position;
layout (location = 1) in vec3 _colour;
layout (location = 2) in vec2 _textureCoordinate;

out vec3 colour;
out vec2 textureCoordinate;

void main() {
    gl_Position = vec4(_position, 1.0f);
    colour = _colour;
    textureCoordinate = _textureCoordinate;
}