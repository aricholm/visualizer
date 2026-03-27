#pragma once

#include "Projector.hpp"
#include "Quad.hpp"
#include "Shader.hpp"
#include <glm/glm.hpp>

class PlaneProjector : public Projector {
public:
    PlaneProjector(const glm::vec3& pos = glm::vec3(0), const glm::vec3& scl = glm::vec3(1), const glm::vec3& rotAxis = glm::vec3(0,0,1), float rotAngle = 0.0f);
    void render(GLuint textureID, Quad& quad, float deltaTime) override;

private:
    glm::vec3 position;
    glm::vec3 scale;
    glm::vec3 rotationAxis;
    float rotationAngle;
    Shader shader;
};