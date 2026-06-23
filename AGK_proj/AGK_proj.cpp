#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <cmath>
#include <iostream>
#include "ShaderUtils.h" 
#include "ShapeUtils.h"
#include "TextLoader.h"
#include "CarHeader.h"

using namespace std;
using namespace glm;

const GLuint WIDTH = 1024, HEIGHT = 768;

int main() {
    //glfw init
    if (!glfwInit()) return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Procedural Car Generator", NULL, NULL);
    if (!window) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);

    if (glewInit() != GLEW_OK) return -1;

    unsigned int cyll_texture;
    glGenTextures(1, &cyll_texture);
    glBindTexture(GL_TEXTURE_2D, cyll_texture);
    if (LoadMipMapFromFile("shaders/Wheel.png")) {cout << "Lucky wheel texture :D" << "\n";};

    unsigned int hull_texture;
    glGenTextures(1, &hull_texture);
    glBindTexture(GL_TEXTURE_2D, hull_texture);
    if (LoadMipMapFromFile("shaders/Hull.png")) {cout << "Lucky hull texture :D" << "\n";};

    unsigned int cabin_texture;
    glGenTextures(1, &cabin_texture);
    glBindTexture(GL_TEXTURE_2D, cabin_texture);
    if (LoadMipMapFromFile("shaders/Cabin.png")) {cout << "Lucky cabin texture :D" << "\n";};

    Car* test_car = new Car(587, 6, 32);

    //Shader shenanigans
    const char* cyll_vertexPath = "shaders/cyll_default.vert";
    const char* cyll_fragPath = "shaders/cyll_default.frag";

    const char* box_vertexPath = "shaders/box_default.vert";
    const char* box_fragPath = "shaders/box_default.frag";

    Shader* cyll_shader = new Shader(cyll_vertexPath, cyll_fragPath);
    Shader* box_shader = new Shader(box_vertexPath, box_fragPath);

    //Matrix setup
    mat4 proj;
    proj = perspective(radians(45.0f), (float)WIDTH / (float)HEIGHT, 0.1f, 100.0f);
    mat4 view = mat4(1.0f);
    view = translate(view, vec3(0.0f, -1.0f, -10.0f));
    view = rotate(view, radians(15.0f), vec3(1.0f, 0.0f, 0.0f));
    mat4 model = mat4(1.0f);

    glEnable(GL_DEPTH_TEST);
    //glCullFace(GL_BACK); 
    //glFrontFace(GL_CCW);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    GLint cyll_viewLoc = glGetUniformLocation(cyll_shader->ID, "view");
    GLint cyll_projectionLoc = glGetUniformLocation(cyll_shader->ID, "projection");

    GLint box_viewLoc = glGetUniformLocation(box_shader->ID, "view");
    GLint box_projectionLoc = glGetUniformLocation(box_shader->ID, "projection");

    //Main loop
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        cyll_shader->Activate();
        glUniformMatrix4fv(cyll_viewLoc, 1, GL_FALSE, value_ptr(view));
        glUniformMatrix4fv(cyll_projectionLoc, 1, GL_FALSE, value_ptr(proj));

        box_shader->Activate();
        glUniformMatrix4fv(box_viewLoc, 1, GL_FALSE, value_ptr(view));
        glUniformMatrix4fv(box_projectionLoc, 1, GL_FALSE, value_ptr(proj));

        mat4 carWorldModel = mat4(1.0f);
        carWorldModel = rotate(carWorldModel, (float)glfwGetTime() * 0.5f, vec3(0.0f, 1.0f, 0.0f));

        test_car->Render(cyll_shader, box_shader, carWorldModel, cyll_texture, hull_texture, cabin_texture);

        glfwSwapBuffers(window);
    }

    delete test_car;
    test_car = nullptr;

    cyll_shader->Delete();
    delete cyll_shader;
    cyll_shader = nullptr;

    glDeleteTextures(1, &cyll_texture);
    
    glfwTerminate();
    return 0;
}