#version 330 core
out vec4 FragmentColour;

in vec3 colour;
in vec2 textureCoordinate;

uniform sampler2D containerTexture;
uniform sampler2D faceTexture;

void main() {
    FragmentColour = mix(texture(containerTexture, textureCoordinate), texture(faceTexture, textureCoordinate), 0.2);
}