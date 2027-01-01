#version 330 core
out vec4 FragmentColour;

uniform vec3 colour;

void main() {
    FragmentColour = vec4(colour, 1.0);
}