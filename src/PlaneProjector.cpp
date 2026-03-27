#include "PlaneProjector.hpp"
#include <glm/gtc/matrix_transform.hpp>

PlaneProjector::PlaneProjector(const glm::vec3& pos, const glm::vec3& scl, const glm::vec3& rotAxis, float rotAngle) : position(pos), scale(scl), rotationAxis(rotAxis), rotationAngle(rotAngle), shader("shaders/projector.vert", "shaders/projector.frag") {
}

void PlaneProjector::render(GLuint textureID, Quad& quad, float deltaTime) {
    glm::mat4 model = glm::translate(glm::mat4(1.0f), position);
    model = glm::rotate(model, rotationAngle, rotationAxis);
    model = glm::scale(model, scale);
    glm::mat4 proj = glm::ortho(-1.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f);
    glm::mat4 mvp = proj * model;

    shader.use();
    shader.setMat4("mvp", mvp);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureID);
    shader.setInt("tex", 0);

    quad.draw();
}