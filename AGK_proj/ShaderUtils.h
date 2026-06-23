#ifndef SHADERUTILS_H

#define SHADERUTILS_H
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <GL/glew.h>

std::string readShaderFile(const char* filePath);
void compileShader(GLint type, GLuint* shaderOBJ, const char* shaderSRC);

class Shader {
public:
	GLuint ID;
	Shader(const char* vertexFile, const char* fragmentFile);

	void Activate();
	void Delete();
};

#endif // !SHADERUTILS_H

