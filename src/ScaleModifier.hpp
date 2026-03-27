#pragma once

#include "Modifier.hpp"
#include "Shader.hpp"

class ScaleModifier : public Modifier {
public:
    ScaleModifier(float sx, float sy);
    void apply(GLuint inputTex, Framebuffer& output, Quad& quad, float deltaTime) override;
    void update(float amplitude) override;

private:
    Shader shader;
    float scale[2];
};