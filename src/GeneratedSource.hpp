#pragma once

#include "Source.hpp"
#include "Texture.hpp"

class GeneratedSource : public Source {
public:
    GeneratedSource(int width = 512, int height = 512);
    GLuint getTextureID() const override { return tex.getID(); }
    void update(float deltaTime) override;

private:
    Texture tex;
    float time = 0.0f;
    int width, height;
};