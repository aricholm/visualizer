#pragma once

#include <glad/gl.h>
#include <string>
#include <functional>

class Texture {
public:
    Texture();
    ~Texture();
    void loadFromFile(const std::string& path);
    void generate(int width, int height, std::function<void(unsigned char* data)> generator);
    GLuint getID() const { return id; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }

private:
    GLuint id;
    int width, height;
};