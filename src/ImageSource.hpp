#pragma once

#include "Source.hpp"
#include "Texture.hpp"

class ImageSource : public Source {
public:
    ImageSource(const std::string& path);
    GLuint getTextureID() const override { return tex.getID(); }
    void update(float deltaTime) override {}

private:
    Texture tex;
};