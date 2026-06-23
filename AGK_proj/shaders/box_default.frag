#version 410 core

out vec4 FragColor;

in vec2 textCoords;
in vec3 passColor;

uniform sampler2D ourTexture;

void main() {
    vec4 texColor = texture(ourTexture, textCoords);
    if(texColor != vec4(251.0/255.0, 242.0/255.0 ,54.0/255.0, 1.0) && texColor != vec4(1.0, 0, 0, 1.0) && texColor != vec4(1.0, 1.0, 254.0/255.0, 1.0)){
        FragColor = texColor * vec4(passColor, 1.0);
    }else{
        FragColor = texColor;
    }   
}