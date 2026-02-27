cmake_minimum_required(VERSION 3.16)
project(GraphSim)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --------------------------------------------------
# Find Packages
# --------------------------------------------------

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

# --------------------------------------------------
# Include Directories
# --------------------------------------------------

include_directories(
    include
    external/imgui
    external/imgui/backends
    ${GLM_INCLUDE_DIRS}
)

# --------------------------------------------------
# Source Files
# --------------------------------------------------

file(GLOB_RECURSE SRC_FILES
    src/*.cpp
)

set(GLAD_SRC
    external/glad/glad.c
)

set(IMGUI_SRC
    external/imgui/imgui.cpp
    external/imgui/imgui_draw.cpp
    external/imgui/imgui_tables.cpp
    external/imgui/imgui_widgets.cpp
    external/imgui/backends/imgui_impl_glfw.cpp
    external/imgui/backends/imgui_impl_opengl3.cpp
)

# --------------------------------------------------
# Executable
# --------------------------------------------------

add_executable(GraphSim
    ${SRC_FILES}
    ${GLAD_SRC}
    ${IMGUI_SRC}
)

# --------------------------------------------------
# Link Libraries
# --------------------------------------------------

target_link_libraries(GraphSim
    OpenGL::GL
    glfw
    glm::glm
)
