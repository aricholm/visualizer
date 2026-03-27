#include "ScaleModifier.hpp"
#include "Quad.hpp"

ScaleModifier::ScaleModifier(float sx, float sy) : scale{sx, sy}, shader("shaders/scale_modifier.vert", "shaders/scale_modifier.frag") {
}

void ScaleModifier::apply(GLuint inputTex, Framebuffer& output, Quad& quad, float deltaTime) {
    output.bind();
    shader.use();
    shader.setVec2("scale", scale[0], scale[1]);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, inputTex);
    shader.setInt("tex", 0);
    quad.draw();
    output.unbind();
}

void ScaleModifier::update(float amplitude) {
    scale[0] = 1.0f + amplitude * 0.5f;
    scale[1] = 1.0f + amplitude * 0.5f;
}