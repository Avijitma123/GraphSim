#pragma once


#include <glad/glad.h>     // MUST COME FIRST
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <imgui.h>   
#include <memory>
#include <vector>

#include "../core/Graph.hpp"
#include "../animation/AnimationEngine.hpp"
#include "Shader.hpp"

class Renderer
{
public:
    Renderer(GLFWwindow* window);
    ~Renderer();

    void beginFrame();
    void endFrame();

    void pollEvents();
    bool shouldClose() const;

    void drawGraph(
        const Graph& graph,
        const std::vector<NodeVisual>& nodeVisuals,
        const std::vector<HighlightEdge>& highlightedEdges
    );

    GLFWwindow* getWindow() const;

private:
    void initBuffers();

private:
    GLFWwindow* window;

    unsigned int VAO;
    unsigned int VBO;

    std::unique_ptr<Shader> shader;
};
