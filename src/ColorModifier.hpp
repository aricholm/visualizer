#pragma once

#include "Modifier.hpp"
#include "Shader.hpp"

class ColorModifier : public Modifier {
public:
    ColorModifier(float r, float g, float b, float a = 1.0f);
    void apply(GLuint inputTex, Framebuffer& output, Quad& quad, float deltaTime) override;
    void update(float amplitude) override;

private:
    Shader shader;
    float tint[4];
};