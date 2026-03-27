cmake_minimum_required(VERSION 3.22)
project(MusicVisualizer LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(visualizer)

# Project structure
target_sources(visualizer PRIVATE
    src/main.cpp
    src/Shader.cpp
    src/Texture.cpp
    src/StaticColorSource.cpp
    src/ImageSource.cpp
    src/GeneratedSource.cpp
    src/ColorModifier.cpp
    src/PositionModifier.cpp
    src/ScaleModifier.cpp
    src/PlaneProjector.cpp
    src/CubeProjector.cpp
    src/Pipeline.cpp
    src/Quad.cpp
    src/Framebuffer.cpp
)

# Include directories for our project
target_include_directories(visualizer PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

#============================================================================
# Dependencies with FetchContent
#============================================================================
include(FetchContent)

# GLFW
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.4
)
FetchContent_MakeAvailable(glfw)
target_link_libraries(visualizer PRIVATE glfw)


# GLAD
set(GLAD_PROFILE "core" CACHE STRING "OpenGL profile (e.g., core, compatibility)")
set(GLAD_API "gl=4.6" CACHE STRING "API type/version pairs (e.g., gl=4.6,gles=3.2)")
set(GLAD_GENERATOR "c" CACHE STRING "Language to generate the binding for (c, c++, d)")
set(GLAD_ALL_EXTENSIONS OFF CACHE BOOL "Generate all extensions")

FetchContent_Declare(
    glad
    GIT_REPOSITORY https://github.com/Dav1dde/glad.git
    GIT_TAG        glad2
    SOURCE_SUBDIR cmake
)

FetchContent_MakeAvailable(glad)
glad_add_library(glad LANGUAGE c API gl:core=4.6)
target_link_libraries(visualizer PRIVATE glad)
find_package(OpenGL REQUIRED)
target_link_libraries(visualizer PRIVATE OpenGL::GL)
if (UNIX AND NOT APPLE)
    target_link_libraries(visualizer PRIVATE "dl")
endif()


# GLM
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG        1.0.1
)
FetchContent_MakeAvailable(glm)
target_include_directories(visualizer PRIVATE ${glm_SOURCE_DIR})


# stb_image
FetchContent_Declare(
    stb
    GIT_REPOSITORY https://github.com/nothings/stb.git
)
FetchContent_MakeAvailable(stb)
target_include_directories(visualizer PRIVATE ${stb_SOURCE_DIR})


# Miniaudio (using direct download to avoid git issues)
# Create a directory to store the header
set(MINIAUDIO_INCLUDE_DIR ${CMAKE_BINARY_DIR}/_deps/miniaudio-include)
file(MAKE_DIRECTORY ${MINIAUDIO_INCLUDE_DIR})

set(MINIAUDIO_URL "https://raw.githubusercontent.com/miniaud/miniaudio/v0.11.21/miniaudio.h")
file(DOWNLOAD ${MINIAUDIO_URL} "${MINIAUDIO_INCLUDE_DIR}/miniaudio.h" SHOW_PROGRESS)

# Add the include directory for our target
target_include_directories(visualizer PRIVATE ${MINIAUDIO_INCLUDE_DIR})
target_compile_definitions(visualizer PRIVATE MA_IMPLEMENTATION)
if (UNIX AND NOT APPLE)
    target_link_libraries(visualizer PRIVATE "pthread" "dl")
endif()
