#include "PositionModifier.hpp"
#include "Quad.hpp"

PositionModifier::PositionModifier(float ox, float oy) : offset{ox, oy}, shader("shaders/position_modifier.vert", "shaders/position_modifier.frag") {
}

void PositionModifier::apply(GLuint inputTex, Framebuffer& output, Quad& quad, float deltaTime) {
    output.bind();
    shader.use();
    shader.setVec2("offset", offset[0], offset[1]);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, inputTex);
    shader.setInt("tex", 0);
    quad.draw();
    output.unbind();
}

void PositionModifier::update(float amplitude) {
    offset[0] = amplitude * 0.2f;
    offset[1] = 0.0f;
}