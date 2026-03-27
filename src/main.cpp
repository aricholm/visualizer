#include <iostream>
#include <vector>
#include <string_view>
#include <memory>
#include <stdexcept>
#include <format>

#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

// Shader sources
constexpr std::string_view vertexShaderSource = R"(
    #version 460 core
    layout (location = 0) in vec3 aPos;
    layout (location = 1) in vec3 aColor;

    out vec3 ourColor;

    void main() {
        gl_Position = vec4(aPos, 1.0);
        ourColor = aColor;
    }
)";

constexpr std::string_view fragmentShaderSource = R"(
    #version 460 core
    out vec4 FragColor;

    in vec3 ourColor;

    void main() {
        FragColor = vec4(ourColor, 1.0);
    }
)";

struct Vertex {
    float x, y, z;
    float r, g, b;
};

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

GLuint create_shader(GLenum type, std::string_view source) {
    GLuint shader = glCreateShader(type);
    const char* src_ptr = source.data();
    glShaderSource(shader, 1, &src_ptr, nullptr);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        throw std::runtime_error(std::format("Shader compilation failed: {}", infoLog));
    }
    return shader;
}

GLuint create_shader_program(GLuint vertex, GLuint fragment) {
    GLuint program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);

    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetProgramInfoLog(program, 512, nullptr, infoLog);
        throw std::runtime_error(std::format("Shader program linking failed: {}", infoLog));
    }
    return program;
}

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

        std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;

        GLuint vertexShader = create_shader(GL_VERTEX_SHADER, vertexShaderSource);
        GLuint fragmentShader = create_shader(GL_FRAGMENT_SHADER, fragmentShaderSource);
        GLuint shaderProgram = create_shader_program(vertexShader, fragmentShader);

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        std::vector<Vertex> vertices = {
            {-0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f},
            {0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f},
            {0.0f,  0.5f, 0.0f, 0.0f, 1.0f, 0.0f}
        };

        GLuint VAO, VBO;
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, x));
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, r));
        glEnableVertexAttribArray(1);

        while (!glfwWindowShouldClose(window.get())) {
            glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            glUseProgram(shaderProgram);
            glBindVertexArray(VAO);
            glDrawArrays(GL_TRIANGLES, 0, 3);

            glfwSwapBuffers(window.get());
            glfwPollEvents();
        }

        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteProgram(shaderProgram);

    } catch (const std::runtime_error& e) {
        std::cerr << e.what() << std::endl;
        return -1;
    }

    return 0;
}

