#version 410 core
out vec4 FragColor;

in vec2 textCoords;

uniform sampler2D ourTexture;

void main() {
    vec4 texColor = texture(ourTexture, textCoords);
    FragColor = texColor;
}