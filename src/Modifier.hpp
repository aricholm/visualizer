#pragma once

#include "Shader.hpp"
#include "Framebuffer.hpp"

class Quad;

class Modifier {
public:
    virtual ~Modifier() = default;
    virtual void apply(GLuint inputTex, Framebuffer& output, Quad& quad, float deltaTime) = 0;
    virtual void update(float amplitude) = 0;
};