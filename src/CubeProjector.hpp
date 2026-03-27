#pragma once

#include "Projector.hpp"
#include "PlaneProjector.hpp"
#include <vector>

class CubeProjector : public Projector {
public:
    CubeProjector(float size = 1.0f);
    void render(GLuint textureID, Quad& quad, float deltaTime) override;

private:
    std::vector<PlaneProjector> faces;
};