#include "CarHeader.h"

void Car::setupBuffers(MeshBuffer& mesh, const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices) {
    glGenVertexArrays(1, &mesh.vao);
    glGenBuffers(1, &mesh.vbo);
    glGenBuffers(1, &mesh.ebo);
    mesh.indexCount = static_cast<GLsizei>(indices.size());

    glBindVertexArray(mesh.vao);
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, u));
    glBindVertexArray(0);
}

void Car::generateCarWheel(float radius, float height, int sectors) {
    vector<Vertex> vertices;
    vector<unsigned int> indices;

    for (int i = 0; i <= sectors; ++i) {
        float percent = (float)i / sectors;

        float atlasU = percent * 0.5f;

        float angle = percent * 2.0f * M_PI;
        float x = radius * cosf(angle);
        float z = radius * sinf(angle);

        vertices.push_back({ x, -height / 2.0f, z, atlasU, 0.0f });
        vertices.push_back({ x,  height / 2.0f, z, atlasU, 1.0f });
    }

    for (int i = 0; i < sectors; ++i) {
        unsigned int b0 = i * 2, t0 = i * 2 + 1;
        unsigned int b1 = (i + 1) * 2, t1 = (i + 1) * 2 + 1;
        indices.push_back(b0); indices.push_back(t0); indices.push_back(b1);
        indices.push_back(b1); indices.push_back(t0); indices.push_back(t1);
    }

    unsigned int bottomCenterIndex = vertices.size();

    vertices.push_back({ 0.0f, -height / 2.0f, 0.0f, 0.75f, 0.5f });

    for (int i = 0; i <= sectors; i++) {
        float angle = i * 2.0f / sectors * M_PI;
        float x = radius * cosf(angle);
        float z = radius * sinf(angle);

        float atlasU = (x / radius) * 0.25f + 0.75f;
        float atlasV = (z / radius) * 0.5 + 0.5f;

        vertices.push_back({ x, -height / 2.0f, z, atlasU, atlasV });
    }

    for (int i = 0; i < sectors; ++i) {
        unsigned int current = bottomCenterIndex + 1 + i;
        unsigned int next = bottomCenterIndex + 1 + ((i + 1) % sectors);
        indices.push_back(bottomCenterIndex);
        indices.push_back(next);
        indices.push_back(current);
    }

    unsigned int topCenterIndex = vertices.size();

    vertices.push_back({ 0.0f, height / 2.0f, 0.0f, 0.75f, 0.5f });

    for (int i = 0; i <= sectors; ++i) {
        float angle = i * 2.0f / sectors * M_PI;
        float x = radius * cosf(angle);
        float z = radius * sinf(angle);

        float atlasU = (x / radius) * 0.25f + 0.75f;
        float atlasV = (z / radius) * 0.5f + 0.5f;

        vertices.push_back({ x, height / 2.0f, z, atlasU, atlasV });
    }

    for (int i = 0; i < sectors; ++i) {
        unsigned int current = topCenterIndex + 1 + i;
        unsigned int next = topCenterIndex + 1 + ((i + 1) % sectors);
        indices.push_back(topCenterIndex);
        indices.push_back(current);
        indices.push_back(next);
    }
    setupBuffers(m_wheelMesh, vertices, indices);
}

void Car::generateBox(float width, float height, float depth) {
    vector<Vertex> vertices;
    vector<unsigned int> indices;

    float w2 = width / 2.0f;
    float h2 = height / 2.0f;
    float d2 = depth / 2.0f;

    //Front face
    vertices.push_back({ -w2, -h2,  d2, 0.0f, 0.5f });
    vertices.push_back({ w2, -h2,  d2, 0.5f, 0.5f });
    vertices.push_back({ w2,  h2,  d2, 0.5f, 1.0f });
    vertices.push_back({ -w2,  h2,  d2, 0.0f, 1.0f });

    //Back face
    vertices.push_back({ w2, -h2, -d2, 0.0f, 0.0f });
    vertices.push_back({ -w2, -h2, -d2, 0.5f, 0.0f });
    vertices.push_back({ -w2,  h2, -d2, 0.5f, 0.5f });
    vertices.push_back({ w2,  h2, -d2, 0.0f, 0.5f });

    //Top face
    vertices.push_back({ -w2,  h2,  d2, 0.5f, 0.5f });
    vertices.push_back({ w2,  h2,  d2, 1.0f, 0.5f });
    vertices.push_back({ w2,  h2, -d2, 1.0f, 1.0f });
    vertices.push_back({ -w2,  h2, -d2, 0.5f, 1.0f });

    //Bottom face
    vertices.push_back({ -w2, -h2, -d2, 0.5f, 0.0f });
    vertices.push_back({ w2, -h2, -d2, 1.0f, 0.0f });
    vertices.push_back({ w2, -h2,  d2, 1.0f, 0.5f });
    vertices.push_back({ -w2, -h2,  d2, 0.5f, 0.5f });

    //Left face
    vertices.push_back({ -w2, -h2, -d2, 0.5f, 0.5f });
    vertices.push_back({ -w2, -h2,  d2, 1.0f, 0.5f });
    vertices.push_back({ -w2,  h2,  d2, 1.0f, 1.0f });
    vertices.push_back({ -w2,  h2, -d2, 0.5f, 1.0f });

    //Right face
    vertices.push_back({ w2, -h2,  d2, 0.5f, 0.5f });
    vertices.push_back({ w2, -h2, -d2, 1.0f, 0.5f });
    vertices.push_back({ w2,  h2, -d2, 1.0f, 1.0f });
    vertices.push_back({ w2,  h2,  d2, 0.5f, 1.0f });

    for (int i = 0; i < 6; ++i) {
        unsigned int offset = i * 4;

        indices.push_back(offset + 0);
        indices.push_back(offset + 1);
        indices.push_back(offset + 3);

        indices.push_back(offset + 1);
        indices.push_back(offset + 2);
        indices.push_back(offset + 3);
    }
    setupBuffers(m_boxMesh, vertices, indices);
}

void Car::setupRandom(int seed, int o_wheelCountOnOneSide, int o_wheelSectors) {
    srand(seed);

    wheelCount = ((rand() % (o_wheelCountOnOneSide)) + 1) * 2;
    wheelSectors = (rand() % (o_wheelSectors)) + 3;
    wheelRadius = randomFloat(seed, 0.2f, 1.0f);
    wheelThickness = randomFloat(seed, 0.2f, 1.0f);
    color = randomColor(seed);

    hullXScale = randomFloat(seed, 1.0f, 3.0f);
    hullYScale = randomFloat(seed, 0.5f, 2.0f);
    hullZScale = randomFloat(seed, 1.0f, 6.0f);

    cabinXscale = randomFloat(seed, 1.0f, 2.0f);
    cabinYScale = randomFloat(seed, 0.5f, 2.0f);
    cabinZScale = randomFloat(seed, 1.0f, 2.0f);
}

Car::Car(int seed = 0, int o_wheelCountOnOneSide = 2, int o_wheelSectors = 3) : seed(seed) {
    setupRandom(seed, o_wheelCountOnOneSide, o_wheelSectors);
    generateBox(1.0f, 1.0f, 1.0f);
    generateCarWheel(wheelRadius, wheelThickness, wheelSectors);

    m_hullLocalMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, 0.0f));
    m_hullLocalMatrix = glm::scale(m_hullLocalMatrix, glm::vec3(hullXScale, hullYScale, hullZScale));

    float cabinYPos = (hullYScale + cabinYScale) / 2.0f;
    float cabinZOffset = -hullYScale * 0.3f;

    m_cabinLocalMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, cabinYPos, cabinZOffset));
    m_cabinLocalMatrix = glm::scale(m_cabinLocalMatrix, glm::vec3(cabinXscale, cabinYScale, cabinZScale));


    float carLength = hullZScale * 0.9f;
    float carWidth = hullXScale + wheelThickness;

    int axleCount = wheelCount / 2;
    for (int i = 0; i < axleCount; ++i) {
        float t = (axleCount > 1) ? (float)i / (axleCount - 1) : 0.5f;
        float zPos = -carLength / 2.0f + t * carLength;

        glm::mat4 leftWheel = glm::translate(glm::mat4(1.0f), glm::vec3(carWidth / 2.0f, -0.2f, zPos));
        leftWheel = glm::rotate(leftWheel, glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
        m_wheelLocalMatrices.push_back(leftWheel);

        glm::mat4 rightWheel = glm::translate(glm::mat4(1.0f), glm::vec3(-carWidth / 2.0f, -0.2f, zPos));
        rightWheel = glm::rotate(rightWheel, glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
        m_wheelLocalMatrices.push_back(rightWheel);
    }
}

Car::~Car() {
    glDeleteVertexArrays(1, &m_boxMesh.vao);
    glDeleteBuffers(1, &m_boxMesh.vbo);
    glDeleteBuffers(1, &m_boxMesh.ebo);

    glDeleteVertexArrays(1, &m_wheelMesh.vao);
    glDeleteBuffers(1, &m_wheelMesh.vbo);
    glDeleteBuffers(1, &m_wheelMesh.ebo);
}

void Car::Render(Shader* wheelShader, Shader* boxShader, const glm::mat4& worldModelMatrix, GLuint wheelTex, GLuint hullTex, GLuint cabinTex) {
    boxShader->Activate();
    GLint boxModelLoc = glGetUniformLocation(boxShader->ID, "model");

    GLint boxColorLoc = glGetUniformLocation(boxShader->ID, "color");
    glUniform3fv(boxColorLoc, 1, glm::value_ptr(color));

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, hullTex);

    //Hull
    glm::mat4 hullFinal = worldModelMatrix * m_hullLocalMatrix;
    glUniformMatrix4fv(boxModelLoc, 1, GL_FALSE, glm::value_ptr(hullFinal));
    glBindVertexArray(m_boxMesh.vao);
    glDrawElements(GL_TRIANGLES, m_boxMesh.indexCount, GL_UNSIGNED_INT, 0);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, cabinTex);

    //Cabin
    glm::mat4 cabinFinal = worldModelMatrix * m_cabinLocalMatrix;
    glUniformMatrix4fv(boxModelLoc, 1, GL_FALSE, glm::value_ptr(cabinFinal));
    glDrawElements(GL_TRIANGLES, m_boxMesh.indexCount, GL_UNSIGNED_INT, 0);

    wheelShader->Activate();
    GLint wheelModelLoc = glGetUniformLocation(wheelShader->ID, "model");

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, wheelTex);

    //Wheels
    glBindVertexArray(m_wheelMesh.vao);
    for (int i = 0; i < wheelCount; ++i) {
        glm::mat4 wheelFinal = worldModelMatrix * m_wheelLocalMatrices[i];
        glUniformMatrix4fv(wheelModelLoc, 1, GL_FALSE, glm::value_ptr(wheelFinal));
        glDrawElements(GL_TRIANGLES, m_wheelMesh.indexCount, GL_UNSIGNED_INT, 0);
    }

    glBindVertexArray(0);
}