#pragma once

#include "Source.hpp"
#include "Modifier.hpp"
#include "Projector.hpp"
#include "Framebuffer.hpp"
#include <memory>
#include <vector>

class Quad;

class Pipeline {
public:
    Pipeline(int width = 512, int height = 512);
    void setSource(std::unique_ptr<Source> src);
    void addModifier(std::unique_ptr<Modifier> mod);
    void setProjector(std::unique_ptr<Projector> proj);
    void setAmplitude(float a);
    void render(Quad& quad, float deltaTime);

private:
    std::unique_ptr<Source> source;
    std::vector<std::unique_ptr<Modifier>> modifiers;
    std::unique_ptr<Projector> projector;
    Framebuffer fbo;
    float amplitude = 0.0f;
};