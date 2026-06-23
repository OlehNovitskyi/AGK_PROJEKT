#include "ShaderUtils.h"

using namespace std;

string readShaderFile(const char* filePath) {
    ifstream shaderFile;
    shaderFile.exceptions(ifstream::failbit | ifstream::badbit);

    try {
        shaderFile.open(filePath);
        stringstream shaderStream;

        shaderStream << shaderFile.rdbuf();

        shaderFile.close();

        return shaderStream.str();
    }
    catch (ifstream::failure& e) {
        cerr << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: " << filePath << endl;
        return "";
    }
}

void compileShader(GLint type, GLuint* shaderOBJ, const char* shaderSRC) {
    *shaderOBJ = glCreateShader(type);
    glShaderSource(*shaderOBJ, 1, &shaderSRC, NULL);
    glCompileShader(*shaderOBJ);
    GLint success;
    glGetShaderiv(*shaderOBJ, GL_COMPILE_STATUS, &success);
    if (!success) {
        GLchar infoLog[512];
        glGetShaderInfoLog(*shaderOBJ, 512, NULL, infoLog);
        std::cerr << "Shader compilation failed:\n" << infoLog << std::endl;

        glDeleteShader(*shaderOBJ);
        *shaderOBJ = 0;
    }
}

Shader::Shader(const char* vertexFile, const char* fragmentFile) {
    GLuint vertexShader;
    GLuint fragmentShader;

    string vertexCodeStr = readShaderFile(vertexFile);
    string fragmentCodeStr = readShaderFile(fragmentFile);

    const char* vertexSource = vertexCodeStr.c_str();
    const char* fragmentSource = fragmentCodeStr.c_str();

    compileShader(GL_VERTEX_SHADER, &vertexShader, vertexSource);
    compileShader(GL_FRAGMENT_SHADER, &fragmentShader, fragmentSource);

    ID = glCreateProgram();
    glAttachShader(ID, vertexShader);
    glAttachShader(ID, fragmentShader);
    glLinkProgram(ID);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

void Shader::Activate() {
    glUseProgram(ID);
}

void Shader::Delete() {
    glDeleteProgram(ID);
}