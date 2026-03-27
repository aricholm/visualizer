#include "CubeProjector.hpp"
#include <glm/glm.hpp>

CubeProjector::CubeProjector(float size) {
    float half = size / 2.0f;
    // Front
    faces.emplace_back(glm::vec3(0, 0, half), glm::vec3(size, size, 1), glm::vec3(0, 0, 1), 0.0f);
    // Back
    faces.emplace_back(glm::vec3(0, 0, -half), glm::vec3(size, size, 1), glm::vec3(0, 0, 1), glm::radians(180.0f));
    // Left
    faces.emplace_back(glm::vec3(-half, 0, 0), glm::vec3(size, size, 1), glm::vec3(0, 1, 0), glm::radians(-90.0f));
    // Right
    faces.emplace_back(glm::vec3(half, 0, 0), glm::vec3(size, size, 1), glm::vec3(0, 1, 0), glm::radians(90.0f));
    // Top
    faces.emplace_back(glm::vec3(0, half, 0), glm::vec3(size, size, 1), glm::vec3(1, 0, 0), glm::radians(90.0f));
    // Bottom
    faces.emplace_back(glm::vec3(0, -half, 0), glm::vec3(size, size, 1), glm::vec3(1, 0, 0), glm::radians(-90.0f));
}

void CubeProjector::render(GLuint textureID, Quad& quad, float deltaTime) {
    for (auto& face : faces) {
        face.render(textureID, quad, deltaTime);
    }
}