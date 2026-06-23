#version 410 core
out vec4 FragColor;

in vec3 ourColor;
//in vec2 TexCoord;

//uniform sampler2D ourTexture;

void main() {
    //vec4 texColor = texture(ourTexture, TexCoord);
    

    //if (gl_FrontFacing) {
    //    FragColor = texColor * ourColor;
    //} 
    //else {
    //    if (texColor.r > 0.95 && texColor.g > 0.95 && texColor.b > 0.95) {
    //        discard;
    //    }
    //    FragColor = texColor * vec4(0.3, 0.3, 0.3, 1.0);
    //}

    FragColor = vec4(ourColor, 1.0);
}