#pragma once

#include <glad/gl.h>

class Quad;

class Projector {
public:
    virtual ~Projector() = default;
    virtual void render(GLuint textureID, Quad& quad, float deltaTime) = 0;
};