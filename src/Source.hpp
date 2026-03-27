#pragma once

#include <glad/gl.h>

class Source {
public:
    virtual ~Source() = default;
    virtual GLuint getTextureID() const = 0;
    virtual void update(float deltaTime) = 0;
};