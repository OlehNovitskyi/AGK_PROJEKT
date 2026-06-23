#ifndef SHAPEUTILS_H

#define SHAPEUTILS_H

#include <vector>
#include <glm/glm.hpp>

#define M_PI 3.141592f;

struct Vertex {
    float x, y, z;    // pos
    float u, v;       // uv
};

float randomFloat(unsigned int seed, float min, float max);
glm::vec3 randomColor(unsigned int seed);

#endif // !SHAPEUTILS_H
