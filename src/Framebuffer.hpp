#pragma once

#include <glad/gl.h>

class Framebuffer {
public:
    Framebuffer(int width, int height);
    ~Framebuffer();
    void bind();
    void unbind();
    GLuint getTextureID() const { return texture; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }

private:
    GLuint fbo;
    GLuint texture;
    int width, height;
};