#pragma once

#include "Source.hpp"
#include "Texture.hpp"

class StaticColorSource : public Source {
public:
    StaticColorSource(float r, float g, float b, float a = 1.0f);
    GLuint getTextureID() const override { return tex.getID(); }
    void update(float deltaTime) override {}

private:
    Texture tex;
};