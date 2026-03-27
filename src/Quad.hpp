#pragma once

#include <glad/gl.h>

class Quad {
public:
    Quad();
    ~Quad();
    void draw();

private:
    GLuint vao, vbo;
};