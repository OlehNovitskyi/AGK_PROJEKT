#include "ShapeUtils.h"

#include <vector>
#include <iostream>
#include <random>
#include <glm/glm.hpp>

using namespace std;

float randomFloat(unsigned int seed, float min, float max) {
    std::mt19937 generator(seed);
    std::uniform_real_distribution<float> distribution(min, max);
    return distribution(generator);
}

glm::vec3 randomColor(unsigned int seed) {
    static std::mt19937 generator_r(seed);
    static std::mt19937 generator_g(seed+2);
    static std::mt19937 generator_b(seed+4);
    static std::uniform_real_distribution<float> distribution(0.0f, 1.0f);
    return glm::vec3(distribution(generator_r), distribution(generator_g), distribution(generator_b));
}