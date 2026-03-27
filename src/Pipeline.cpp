#include "Pipeline.hpp"
#include "Quad.hpp"

Pipeline::Pipeline(int width, int height) : fbo(width, height) {}

void Pipeline::setSource(std::unique_ptr<Source> src) {
    source = std::move(src);
}

void Pipeline::addModifier(std::unique_ptr<Modifier> mod) {
    modifiers.push_back(std::move(mod));
}

void Pipeline::setProjector(std::unique_ptr<Projector> proj) {
    projector = std::move(proj);
}

void Pipeline::setAmplitude(float a) {
    amplitude = a;
}

void Pipeline::render(Quad& quad, float deltaTime) {
    if (!source || !projector) return;

    for (auto& mod : modifiers) {
        mod->update(amplitude);
    }

    source->update(deltaTime);
    GLuint currentTex = source->getTextureID();

    for (auto& mod : modifiers) {
        mod->apply(currentTex, fbo, quad, deltaTime);
        currentTex = fbo.getTextureID();
    }

    projector->render(currentTex, quad, deltaTime);
}