#include "ColorModifier.hpp"
#include "Quad.hpp"

ColorModifier::ColorModifier(float r, float g, float b, float a) : tint{r, g, b, a}, shader("shaders/color_modifier.vert", "shaders/color_modifier.frag") {
}

void ColorModifier::apply(GLuint inputTex, Framebuffer& output, Quad& quad, float deltaTime) {
    output.bind();
    shader.use();
    shader.setVec4("tint", tint[0], tint[1], tint[2], tint[3]);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, inputTex);
    shader.setInt("tex", 0);
    quad.draw();
    output.unbind();
}

void ColorModifier::update(float amplitude) {
    tint[0] = 0.5f + amplitude * 0.5f;
    tint[1] = 1.0f;
    tint[2] = 0.5f;
    tint[3] = 1.0f;
}