// #include "Renderer.hpp"
// #include <glad/glad.h>
// #include <glm/glm.hpp>
// #include <cmath>


// static ImVec2 ndcToScreen(float x, float y, GLFWwindow* window)
// {
//     int width, height;
//     glfwGetFramebufferSize(window, &width, &height);

//     float screenX = (x * 0.5f + 0.5f) * width;
//     float screenY = (-y * 0.5f + 0.5f) * height;

//     return ImVec2(screenX, screenY);
// }


// ////////////////////////////////////////////////////////////
// // Shaders
// ////////////////////////////////////////////////////////////

// static const char* vertexSrc = R"(
// #version 330 core
// layout(location = 0) in vec2 aPos;
// uniform vec3 uColor;
// out vec3 color;
// void main()
// {
//     gl_Position = vec4(aPos, 0.0, 1.0);
//     color = uColor;
// }
// )";

// static const char* fragmentSrc = R"(
// #version 330 core
// in vec3 color;
// out vec4 FragColor;
// void main()
// {
//     FragColor = vec4(color, 1.0);
// }
// )";

// ////////////////////////////////////////////////////////////
// // Constructor
// ////////////////////////////////////////////////////////////

// Renderer::Renderer(GLFWwindow* win)
//     : window(win)
// {
//     glEnable(GL_BLEND);
//     glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

//     shader = std::make_unique<Shader>(vertexSrc, fragmentSrc);
//     initBuffers();
// }

// Renderer::~Renderer()
// {
//     glDeleteVertexArrays(1, &VAO);
//     glDeleteBuffers(1, &VBO);
// }

// void Renderer::initBuffers()
// {
//     glGenVertexArrays(1, &VAO);
//     glGenBuffers(1, &VBO);
// }

// ////////////////////////////////////////////////////////////
// // Frame Control
// ////////////////////////////////////////////////////////////

// void Renderer::beginFrame()
// {
//     glClearColor(0.08f, 0.08f, 0.1f, 1.0f);
//     glClear(GL_COLOR_BUFFER_BIT);
// }

// void Renderer::endFrame()
// {
//     glfwSwapBuffers(window);
// }

// void Renderer::pollEvents()
// {
//     glfwPollEvents();
// }

// bool Renderer::shouldClose() const
// {
//     return glfwWindowShouldClose(window);
// }

// GLFWwindow* Renderer::getWindow() const
// {
//     return window;
// }



// ////////////////////////////////////////////////////////////
// // Draw Graph with Animation
// ////////////////////////////////////////////////////////////

// void Renderer::drawGraph(
//     const Graph& graph,
//     const std::vector<NodeVisual>& nodeVisuals,
//     const std::vector<HighlightEdge>& highlightedEdges
// )
// {
//     shader->bind();
//     glBindVertexArray(VAO);
//     glBindBuffer(GL_ARRAY_BUFFER, VBO);

//     ////////////////////////////////////////////////////////////
//     // 1️⃣ Draw Normal Edges
//     ////////////////////////////////////////////////////////////

//     std::vector<float> edgeVertices;

//     for (int u = 0; u < graph.size(); u++)
//     {
//         for (int v : graph.neighbors(u))
//         {
//             auto posU = graph.positions()[u];
//             auto posV = graph.positions()[v];

//             edgeVertices.push_back(posU.first);
//             edgeVertices.push_back(posU.second);
//             edgeVertices.push_back(posV.first);
//             edgeVertices.push_back(posV.second);
//         }
//     }

//     if (!edgeVertices.empty())
//     {
//         glBufferData(GL_ARRAY_BUFFER,
//                      edgeVertices.size() * sizeof(float),
//                      edgeVertices.data(),
//                      GL_DYNAMIC_DRAW);

//         glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE,
//                               2 * sizeof(float), (void*)0);
//         glEnableVertexAttribArray(0);

//         shader->setVec3("uColor", glm::vec3(1.0f));
//         glDrawArrays(GL_LINES, 0, edgeVertices.size() / 2);
//     }

//     ////////////////////////////////////////////////////////////
//     // 2️⃣ Draw Highlighted Edges (Glow Effect)
//     ////////////////////////////////////////////////////////////

//     for (const auto& edge : highlightedEdges)
//     {
//         if (edge.intensity <= 0.0f)
//             continue;

//         auto posU = graph.positions()[edge.u];
//         auto posV = graph.positions()[edge.v];

//         float glow = edge.intensity;

//         float line[4] = {
//             posU.first, posU.second,
//             posV.first, posV.second
//         };

//         glBufferData(GL_ARRAY_BUFFER,
//                      sizeof(line),
//                      line,
//                      GL_DYNAMIC_DRAW);

//         glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE,
//                               2 * sizeof(float), (void*)0);
//         glEnableVertexAttribArray(0);

//         // Orange glow
//         shader->setVec3("uColor",
//             glm::vec3(1.0f, 0.6f, 0.1f) * glow);

//         glDrawArrays(GL_LINES, 0, 2);
//     }

//     ////////////////////////////////////////////////////////////
//     // 3️⃣ Draw Nodes
//     ////////////////////////////////////////////////////////////

//     for (int i = 0; i < graph.size(); i++)
//     {
//         auto pos = graph.positions()[i];

//         std::vector<float> circle;

//         circle.push_back(pos.first);
//         circle.push_back(pos.second);

//         float radius = 0.06f;
//         int segments = 32;

//         for (int j = 0; j <= segments; j++)
//         {
//             float theta = 2.0f * 3.1415926f * j / segments;
//             circle.push_back(pos.first + cos(theta) * radius);
//             circle.push_back(pos.second + sin(theta) * radius);
//         }

//         glBufferData(GL_ARRAY_BUFFER,
//                      circle.size() * sizeof(float),
//                      circle.data(),
//                      GL_DYNAMIC_DRAW);

//         glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE,
//                               2 * sizeof(float), (void*)0);
//         glEnableVertexAttribArray(0);

//         shader->setVec3("uColor",
//             nodeVisuals[i].currentColor);

//         glDrawArrays(GL_TRIANGLE_FAN, 0, circle.size() / 2);


//         // === Draw Node Label ===
//         auto drawList = ImGui::GetForegroundDrawList();

//         ImVec2 screenPos = ndcToScreen(pos.first, pos.second, window);
//         std::string label = std::to_string(i);

//         ImVec2 textSize = ImGui::CalcTextSize(label.c_str());

//         drawList->AddText(
//         ImVec2(screenPos.x - textSize.x * 0.5f,
//            screenPos.y - textSize.y * 0.5f),
//         IM_COL32(255, 255, 255, 255),
//         label.c_str());

//     }

//     shader->unbind();
// }







// #include "Renderer.hpp"
// #include <glm/glm.hpp>
// #include <cmath>
// #include <string>

// ////////////////////////////////////////////////////////////
// // Convert NDC → Screen (ImGui Space)
// ////////////////////////////////////////////////////////////

// static ImVec2 ndcToScreen(float x, float y, GLFWwindow* window)
// {
//     int width, height;
//     glfwGetFramebufferSize(window, &width, &height);

//     float screenX = (x * 0.5f + 0.5f) * width;
//     float screenY = (-y * 0.5f + 0.5f) * height;

//     return ImVec2(screenX, screenY);
// }

// ////////////////////////////////////////////////////////////
// // Shaders
// ////////////////////////////////////////////////////////////

// static const char* vertexSrc = R"(
// #version 330 core
// layout(location = 0) in vec2 aPos;
// uniform vec3 uColor;
// out vec3 color;
// void main()
// {
//     gl_Position = vec4(aPos, 0.0, 1.0);
//     color = uColor;
// }
// )";

// static const char* fragmentSrc = R"(
// #version 330 core
// in vec3 color;
// out vec4 FragColor;
// void main()
// {
//     FragColor = vec4(color, 1.0);
// }
// )";

// ////////////////////////////////////////////////////////////
// // Constructor
// ////////////////////////////////////////////////////////////

// Renderer::Renderer(GLFWwindow* win)
//     : window(win)
// {
//     glEnable(GL_BLEND);
//     glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

//     shader = std::make_unique<Shader>(vertexSrc, fragmentSrc);
//     initBuffers();
// }

// Renderer::~Renderer()
// {
//     glDeleteVertexArrays(1, &VAO);
//     glDeleteBuffers(1, &VBO);
// }

// void Renderer::initBuffers()
// {
//     glGenVertexArrays(1, &VAO);
//     glGenBuffers(1, &VBO);
// }

// ////////////////////////////////////////////////////////////
// // Frame Control
// ////////////////////////////////////////////////////////////

// void Renderer::beginFrame()
// {
//     glClearColor(0.08f, 0.08f, 0.1f, 1.0f);
//     glClear(GL_COLOR_BUFFER_BIT);
// }

// void Renderer::endFrame()
// {
//     glfwSwapBuffers(window);
// }

// void Renderer::pollEvents()
// {
//     glfwPollEvents();
// }

// bool Renderer::shouldClose() const
// {
//     return glfwWindowShouldClose(window);
// }

// GLFWwindow* Renderer::getWindow() const
// {
//     return window;
// }

// ////////////////////////////////////////////////////////////
// // Draw Graph
// ////////////////////////////////////////////////////////////

// void Renderer::drawGraph(
//     const Graph& graph,
//     const std::vector<NodeVisual>& nodeVisuals,
//     const std::vector<HighlightEdge>& highlightedEdges
// )
// {
//     shader->bind();
//     glBindVertexArray(VAO);
//     glBindBuffer(GL_ARRAY_BUFFER, VBO);

//     auto drawList = ImGui::GetForegroundDrawList();

//     ////////////////////////////////////////////////////////////
//     // 1️⃣ Draw Normal Edges
//     ////////////////////////////////////////////////////////////

//     for (int u = 0; u < graph.size(); u++)
//     {
//         for (int v : graph.neighbors(u))
//         {
//             // Prevent duplicate drawing for undirected graph
//             if (u > v) continue;

//             auto posU = graph.positions()[u];
//             auto posV = graph.positions()[v];

//             float line[4] = {
//                 posU.first, posU.second,
//                 posV.first, posV.second
//             };

//             glBufferData(GL_ARRAY_BUFFER,
//                          sizeof(line),
//                          line,
//                          GL_DYNAMIC_DRAW);

//             glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE,
//                                   2 * sizeof(float), (void*)0);
//             glEnableVertexAttribArray(0);

//             shader->setVec3("uColor", glm::vec3(1.0f));
//             glDrawArrays(GL_LINES, 0, 2);

//             ////////////////////////////////////////////////////////
//             // Draw Edge Weight (Below Edge)
//             ////////////////////////////////////////////////////////

//             float midX = (posU.first + posV.first) * 0.5f;
//             float midY = (posU.second + posV.second) * 0.5f;

//             ImVec2 screenMid = ndcToScreen(midX, midY, window);

//             std::string weightStr = "1";  // Unweighted graph

//             ImVec2 textSize = ImGui::CalcTextSize(weightStr.c_str());

//             drawList->AddText(
//                 ImVec2(screenMid.x - textSize.x * 0.5f,
//                        screenMid.y + 6),
//                 IM_COL32(255, 200, 100, 255),
//                 weightStr.c_str()
//             );
//         }
//     }

//     ////////////////////////////////////////////////////////////
//     // 2️⃣ Draw Highlighted Edges
//     ////////////////////////////////////////////////////////////

//     for (const auto& edge : highlightedEdges)
//     {
//         if (edge.intensity <= 0.0f)
//             continue;

//         auto posU = graph.positions()[edge.u];
//         auto posV = graph.positions()[edge.v];

//         float glow = edge.intensity;

//         float line[4] = {
//             posU.first, posU.second,
//             posV.first, posV.second
//         };

//         glBufferData(GL_ARRAY_BUFFER,
//                      sizeof(line),
//                      line,
//                      GL_DYNAMIC_DRAW);

//         glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE,
//                               2 * sizeof(float), (void*)0);
//         glEnableVertexAttribArray(0);

//         shader->setVec3("uColor",
//                         glm::vec3(1.0f, 0.6f, 0.1f) * glow);

//         glDrawArrays(GL_LINES, 0, 2);
//     }

//     ////////////////////////////////////////////////////////////
//     // 3️⃣ Draw Nodes
//     ////////////////////////////////////////////////////////////

//     for (int i = 0; i < graph.size(); i++)
//     {
//         auto pos = graph.positions()[i];

//         std::vector<float> circle;

//         circle.push_back(pos.first);
//         circle.push_back(pos.second);

//         float radius = 0.06f;
//         int segments = 32;

//         for (int j = 0; j <= segments; j++)
//         {
//             float theta = 2.0f * 3.1415926f * j / segments;
//             circle.push_back(pos.first + cos(theta) * radius);
//             circle.push_back(pos.second + sin(theta) * radius);
//         }

//         glBufferData(GL_ARRAY_BUFFER,
//                      circle.size() * sizeof(float),
//                      circle.data(),
//                      GL_DYNAMIC_DRAW);

//         glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE,
//                               2 * sizeof(float), (void*)0);
//         glEnableVertexAttribArray(0);

//         shader->setVec3("uColor",
//                         nodeVisuals[i].currentColor);

//         glDrawArrays(GL_TRIANGLE_FAN, 0, circle.size() / 2);

//         ////////////////////////////////////////////////////////
//         // Draw Node Label (Centered)
//         ////////////////////////////////////////////////////////

//         ImVec2 screenPos = ndcToScreen(pos.first, pos.second, window);
//         std::string label = std::to_string(i);

//         ImVec2 textSize = ImGui::CalcTextSize(label.c_str());

//         drawList->AddText(
//             ImVec2(screenPos.x - textSize.x * 0.5f,
//                    screenPos.y - textSize.y * 0.5f),
//             IM_COL32(255, 255, 255, 255),
//             label.c_str()
//         );
//     }

//     shader->unbind();
// }





#include "Renderer.hpp"
#include <glm/glm.hpp>
#include <cmath>
#include <string>

////////////////////////////////////////////////////////////
// Convert NDC → Screen (ImGui Space)
////////////////////////////////////////////////////////////

static ImVec2 ndcToScreen(float x, float y, GLFWwindow* window)
{
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);

    float screenX = (x * 0.5f + 0.5f) * width;
    float screenY = (-y * 0.5f + 0.5f) * height;

    return ImVec2(screenX, screenY);
}

////////////////////////////////////////////////////////////
// Shaders
////////////////////////////////////////////////////////////

static const char* vertexSrc = R"(
#version 330 core
layout(location = 0) in vec2 aPos;
uniform vec3 uColor;
out vec3 color;
void main()
{
    gl_Position = vec4(aPos, 0.0, 1.0);
    color = uColor;
}
)";

static const char* fragmentSrc = R"(
#version 330 core
in vec3 color;
out vec4 FragColor;
void main()
{
    FragColor = vec4(color, 1.0);
}
)";

////////////////////////////////////////////////////////////
// Constructor
////////////////////////////////////////////////////////////

Renderer::Renderer(GLFWwindow* win)
    : window(win)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    shader = std::make_unique<Shader>(vertexSrc, fragmentSrc);
    initBuffers();
}

Renderer::~Renderer()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void Renderer::initBuffers()
{
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
}

////////////////////////////////////////////////////////////
// Frame Control
////////////////////////////////////////////////////////////

void Renderer::beginFrame()
{
    glClearColor(0.08f, 0.08f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
}

void Renderer::endFrame()
{
    glfwSwapBuffers(window);
}

void Renderer::pollEvents()
{
    glfwPollEvents();
}

bool Renderer::shouldClose() const
{
    return glfwWindowShouldClose(window);
}

GLFWwindow* Renderer::getWindow() const
{
    return window;
}

////////////////////////////////////////////////////////////
// Draw Graph
////////////////////////////////////////////////////////////

void Renderer::drawGraph(
    const Graph& graph,
    const std::vector<NodeVisual>& nodeVisuals,
    const std::vector<HighlightEdge>& highlightedEdges
)
{
    shader->bind();
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    auto drawList = ImGui::GetForegroundDrawList();

    ////////////////////////////////////////////////////////////
    // 1️⃣ Draw Normal Edges
    ////////////////////////////////////////////////////////////

    glLineWidth(1.0f);

    for (int u = 0; u < graph.size(); u++)
    {
        for (auto [v, weight] : graph.neighbors(u))
        {
            if (!graph.isDirected() && u > v)
                continue;

            auto posU = graph.positions()[u];
            auto posV = graph.positions()[v];

            float line[4] = {
                posU.first, posU.second,
                posV.first, posV.second
            };

            glBufferData(GL_ARRAY_BUFFER,
                         sizeof(line),
                         line,
                         GL_DYNAMIC_DRAW);

            glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE,
                                  2 * sizeof(float), (void*)0);
            glEnableVertexAttribArray(0);

            shader->setVec3("uColor", glm::vec3(0.7f));
            glDrawArrays(GL_LINES, 0, 2);

            // ---- Draw Weight ----
            float midX = (posU.first + posV.first) * 0.5f;
            float midY = (posU.second + posV.second) * 0.5f;

            ImVec2 screenMid = ndcToScreen(midX, midY, window);
            std::string weightStr = std::to_string(weight);

            ImVec2 textSize = ImGui::CalcTextSize(weightStr.c_str());

            drawList->AddText(
                ImVec2(screenMid.x - textSize.x * 0.5f,
                       screenMid.y + 6),
                IM_COL32(255, 200, 100, 255),
                weightStr.c_str()
            );
        }
    }

    ////////////////////////////////////////////////////////////
    // 2️⃣ Draw Highlighted Edges (Shortest Path / MST)
    ////////////////////////////////////////////////////////////

    for (const auto& edge : highlightedEdges)
    {
        if (edge.intensity <= 0.0f)
            continue;

        auto posU = graph.positions()[edge.u];
        auto posV = graph.positions()[edge.v];

        float line[4] = {
            posU.first, posU.second,
            posV.first, posV.second
        };

        glBufferData(GL_ARRAY_BUFFER,
                     sizeof(line),
                     line,
                     GL_DYNAMIC_DRAW);

        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE,
                              2 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        ////////////////////////////////////////////////////////
        // 🔥 Use thickness from animation engine
        ////////////////////////////////////////////////////////

        glLineWidth(edge.thickness);

        ////////////////////////////////////////////////////////
        // 🔥 Fade only if intensity < 1
        ////////////////////////////////////////////////////////

        glm::vec3 baseColor = glm::vec3(0.0f, 0.9f, 1.0f); // cyan

        glm::vec3 finalColor = baseColor * edge.intensity;

        shader->setVec3("uColor", finalColor);

        glDrawArrays(GL_LINES, 0, 2);
    }

    glLineWidth(1.0f); // reset

    ////////////////////////////////////////////////////////////
    // 3️⃣ Draw Nodes
    ////////////////////////////////////////////////////////////

    for (int i = 0; i < graph.size(); i++)
    {
        auto pos = graph.positions()[i];

        std::vector<float> circle;

        circle.push_back(pos.first);
        circle.push_back(pos.second);

        float radius = 0.065f;
        int segments = 32;

        for (int j = 0; j <= segments; j++)
        {
            float theta = 2.0f * 3.1415926f * j / segments;
            circle.push_back(pos.first + cos(theta) * radius);
            circle.push_back(pos.second + sin(theta) * radius);
        }

        glBufferData(GL_ARRAY_BUFFER,
                     circle.size() * sizeof(float),
                     circle.data(),
                     GL_DYNAMIC_DRAW);

        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE,
                              2 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        //////////////////////////////////////////////////////
        // ✅ Use animation engine color directly
        //////////////////////////////////////////////////////

        shader->setVec3("uColor", nodeVisuals[i].currentColor);
        glDrawArrays(GL_TRIANGLE_FAN, 0, circle.size() / 2);

        //////////////////////////////////////////////////////
        // 🏷 Node Label
        //////////////////////////////////////////////////////

        ImVec2 screenPos = ndcToScreen(pos.first, pos.second, window);

        std::string label = std::to_string(i);

        if (nodeVisuals[i].distance >= 0)
            label += "\n" + std::to_string(nodeVisuals[i].distance);

        ImVec2 textSize = ImGui::CalcTextSize(label.c_str());

        drawList->AddText(
            ImVec2(screenPos.x - textSize.x * 0.5f,
                   screenPos.y - textSize.y * 0.5f),
            IM_COL32(255, 255, 255, 255),
            label.c_str()
        );
    }

    shader->unbind();
}
