#pragma once

#include "Modifier.hpp"
#include "Shader.hpp"

class PositionModifier : public Modifier {
public:
    PositionModifier(float ox, float oy);
    void apply(GLuint inputTex, Framebuffer& output, Quad& quad, float deltaTime) override;
    void update(float amplitude) override;

private:
    Shader shader;
    float offset[2];
};