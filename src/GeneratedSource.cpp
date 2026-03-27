#include "GeneratedSource.hpp"
#include <cmath>

GeneratedSource::GeneratedSource(int w, int h) : width(w), height(h) {
    tex.generate(width, height, [this](unsigned char* data) {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                int idx = (y * width + x) * 4;
                float u = static_cast<float>(x) / width;
                float v = static_cast<float>(y) / height;
                float r = 0.5f + 0.5f * sin(u * 10 + time);
                float g = 0.5f + 0.5f * cos(v * 10 + time);
                float b = 0.5f + 0.5f * sin((u + v) * 5 + time);
                data[idx] = static_cast<unsigned char>(r * 255);
                data[idx + 1] = static_cast<unsigned char>(g * 255);
                data[idx + 2] = static_cast<unsigned char>(b * 255);
                data[idx + 3] = 255;
            }
        }
    });
}

void GeneratedSource::update(float deltaTime) {
    time += deltaTime;
    tex.generate(width, height, [this](unsigned char* data) {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                int idx = (y * width + x) * 4;
                float u = static_cast<float>(x) / width;
                float v = static_cast<float>(y) / height;
                float r = 0.5f + 0.5f * sin(u * 10 + time);
                float g = 0.5f + 0.5f * cos(v * 10 + time);
                float b = 0.5f + 0.5f * sin((u + v) * 5 + time);
                data[idx] = static_cast<unsigned char>(r * 255);
                data[idx + 1] = static_cast<unsigned char>(g * 255);
                data[idx + 2] = static_cast<unsigned char>(b * 255);
                data[idx + 3] = 255;
            }
        }
    });
}