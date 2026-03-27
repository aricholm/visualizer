#include "StaticColorSource.hpp"

StaticColorSource::StaticColorSource(float r, float g, float b, float a) {
    tex.generate(1, 1, [r, g, b, a](unsigned char* data) {
        data[0] = static_cast<unsigned char>(r * 255);
        data[1] = static_cast<unsigned char>(g * 255);
        data[2] = static_cast<unsigned char>(b * 255);
        data[3] = static_cast<unsigned char>(a * 255);
    });
}