#ifndef CARHEADER_H

#define CARHEADER_H

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include "ShaderUtils.h"
#include "ShapeUtils.h"

using namespace std;

class Car {
private:
    struct MeshBuffer {
        GLuint vao = 0, vbo = 0, ebo = 0;
        GLsizei indexCount = 0;
    };
    MeshBuffer m_boxMesh;
    MeshBuffer m_wheelMesh;

    int seed;
    int wheelCount;
    int wheelSectors;
    float wheelRadius;
    float wheelThickness;

    float hullXScale;
    float hullYScale;
    float hullZScale;

    float cabinXscale;
    float cabinYScale;
    float cabinZScale;

    glm::vec3 color;

    glm::mat4 m_hullLocalMatrix;
    glm::mat4 m_cabinLocalMatrix;
    std::vector<glm::mat4> m_wheelLocalMatrices;

    void setupBuffers(MeshBuffer& mesh, const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
    void generateCarWheel(float radius, float height, int sectors);
    void generateBox(float width, float height, float depth);
    void setupRandom(int seed, int o_wheelCountOnOneSide, int o_wheelSectors);
public:
    Car(int seed, int o_wheelCountOnOneSide, int o_wheelSectors);
    ~Car();
    void Render(Shader* wheelShader, Shader* boxShader, const glm::mat4& worldModelMatrix, GLuint wheelTex, GLuint hullTex, GLuint cabinTex);
};

#endif // !CARHEADER.H

