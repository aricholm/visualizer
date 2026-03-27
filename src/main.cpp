#include <iostream>
#include <vector>
#include <string_view>
#include <memory>
#include <stdexcept>
#include <format>
#include <filesystem>

#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

// New includes
#include "Quad.hpp"
#include "Pipeline.hpp"
#include "StaticColorSource.hpp"
#include "ImageSource.hpp"
#include "GeneratedSource.hpp"
#include "ColorModifier.hpp"
#include "PositionModifier.hpp"
#include "ScaleModifier.hpp"
#include "PlaneProjector.hpp"
#include "CubeProjector.hpp"

class GlfwRaii {
public:
    GlfwRaii() {
        if (!glfwInit()) {
            throw std::runtime_error("Failed to initialize GLFW");
        }
    }
    ~GlfwRaii() {
        glfwTerminate();
    }
    GlfwRaii(const GlfwRaii&) = delete;
    GlfwRaii& operator=(const GlfwRaii&) = delete;
};

void error_callback(int error, const char* description) {
    std::cerr << std::format("Error: {}", description) << std::endl;
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}

int main() {
    try {
        GlfwRaii glfw;
        glfwSetErrorCallback(error_callback);

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        auto window_deleter = [](GLFWwindow* w) { glfwDestroyWindow(w); };
        std::unique_ptr<GLFWwindow, decltype(window_deleter)> window(
            glfwCreateWindow(800, 600, "Music Visualizer", nullptr, nullptr),
            window_deleter
        );

        if (!window) {
            throw std::runtime_error("Failed to create GLFW window");
        }

        glfwSetKeyCallback(window.get(), key_callback);
        glfwMakeContextCurrent(window.get());

        if (!gladLoadGL(reinterpret_cast<GLADloadfunc>(glfwGetProcAddress))) {
            throw std::runtime_error("Failed to initialize GLAD");
        }

        std::filesystem::current_path(std::filesystem::current_path().parent_path());

        std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;

        Quad quad;
        Pipeline pipeline;
        pipeline.setSource(std::make_unique<GeneratedSource>());
        pipeline.addModifier(std::make_unique<ColorModifier>(0.5f, 1.0f, 0.5f));
        pipeline.addModifier(std::make_unique<PositionModifier>(0.1f, 0.0f));
        pipeline.addModifier(std::make_unique<ScaleModifier>(1.0f, 1.0f));
        pipeline.setProjector(std::make_unique<CubeProjector>(1.0f));

        while (!glfwWindowShouldClose(window.get())) {
            glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            pipeline.setAmplitude(0.1f);  // Test value
            pipeline.render(quad, 0.016f);
            glfwSwapBuffers(window.get());
            glfwPollEvents();
        }

    } catch (const std::runtime_error& e) {
        std::cerr << e.what() << std::endl;
        return -1;
    }

    return 0;
}

