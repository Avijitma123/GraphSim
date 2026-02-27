#include "UILayer.hpp"
#include "../app/Application.hpp"
#include "../utils/MatrixParser.hpp"
#include "../algorithms/AlgorithmFactory.hpp"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

////////////////////////////////////////////////////////////
// Constructor / Destructor
////////////////////////////////////////////////////////////

UILayer::UILayer(GLFWwindow* win, Application* application)
    : window(win), app(application)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    ImGui::StyleColorsDark();
}

UILayer::~UILayer()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

////////////////////////////////////////////////////////////
// Update
////////////////////////////////////////////////////////////

void UILayer::update(AppState& state)
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    switch (state)
    {
        case AppState::MatrixInput:
            renderMatrixInput(state);
            break;

        case AppState::ModeSelection:
            renderModeSelection(state);
            break;

        case AppState::Simulation:
            renderSimulationPanel(state);
            break;

        default:
            break;
    }
}

void UILayer::render()
{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

////////////////////////////////////////////////////////////
// MATRIX INPUT
////////////////////////////////////////////////////////////

void UILayer::renderMatrixInput(AppState& state)
{
    ImGui::Begin("Adjacency Matrix Input");

    ImGui::Text("Enter adjacency matrix (space separated)");
    ImGui::Separator();

    ImGui::InputTextMultiline(
        "##matrix",
        matrixInputBuffer,
        sizeof(matrixInputBuffer),
        ImVec2(500, 250)
    );

    ImGui::Spacing();

    if (ImGui::Button("Build Graph"))
    {
        auto matrix = MatrixParser::parse(std::string(matrixInputBuffer));

        if (!matrix.empty())
        {
            app->getGraph().buildFromMatrix(matrix);
            app->setState(AppState::ModeSelection);
        }
    }

    ImGui::End();
}

////////////////////////////////////////////////////////////
// MODE SELECTION (Final Professional Version)
////////////////////////////////////////////////////////////

void UILayer::renderModeSelection(AppState& state)
{
    static int algorithmIndex = 0;
    static int sourceNode = 0;
    static int destNode = 0;
    static bool showFullTree = true;

    ImGui::Begin("Algorithm Selection");

    const char* algorithms[] =
    {
        "BFS",
        "DFS",
        "Dijkstra",
        "Bellman-Ford",
        "Prim (MST)",
        "Kruskal (MST)",
        "Topological Sort"
    };

    ImGui::Combo("Algorithm",
                 &algorithmIndex,
                 algorithms,
                 IM_ARRAYSIZE(algorithms));

    ImGui::Separator();

    ////////////////////////////////////////////////////////////
    // Input Controls
    ////////////////////////////////////////////////////////////

    AlgorithmType type =
        static_cast<AlgorithmType>(algorithmIndex);

    bool needsSource =
        (type == AlgorithmType::BFS ||
         type == AlgorithmType::DFS ||
         type == AlgorithmType::Dijkstra ||
         type == AlgorithmType::BellmanFord);

    bool needsDestination =
        (type == AlgorithmType::Dijkstra ||
         type == AlgorithmType::BellmanFord);

    if (needsSource)
    {
        ImGui::InputInt("Source Node", &sourceNode);
        sourceNode = std::max(0, sourceNode);
    }

    if (needsDestination)
    {
        ImGui::InputInt("Destination Node", &destNode);
        destNode = std::max(0, destNode);

        ImGui::Checkbox("Show Full Shortest Path Tree",
                        &showFullTree);
    }

    ImGui::Spacing();
    ImGui::Separator();

    ////////////////////////////////////////////////////////////
    // Run Button
    ////////////////////////////////////////////////////////////

    if (ImGui::Button("Run Algorithm", ImVec2(200, 35)))
    {
        int destination = -1;

        if (needsDestination)
        {
            destination = showFullTree ? -1 : destNode;
        }

        app->runAlgorithm(type,
                          sourceNode,
                          destination);
    }

    ImGui::Spacing();

    if (ImGui::Button("Back to Matrix Input"))
    {
        app->setState(AppState::MatrixInput);
    }

    ImGui::End();
}

////////////////////////////////////////////////////////////
// SIMULATION PANEL (With Playback + PQ Visual)
////////////////////////////////////////////////////////////

void UILayer::renderSimulationPanel(AppState& state)
{
    ////////////////////////////////////////////////////////////
    // LEFT CONTROL PANEL
    ////////////////////////////////////////////////////////////

    ImGui::Begin("Simulation Controls");

    ImGui::Text("Simulation Running...");
    ImGui::Separator();

    if (ImGui::Button("Restart"))
    {
        app->restartSimulation();
    }

    ImGui::SameLine();

    if (ImGui::Button("Back"))
    {
        app->setState(AppState::ModeSelection);
    }

    ImGui::Separator();
    ImGui::Text("Playback Speed");

    static float speed = 1.0f;

    if (ImGui::SliderFloat("Speed",
                           &speed,
                           0.1f,
                           3.0f))
    {
        app->setPlaybackSpeed(speed);
    }

    ImGui::End();


    ////////////////////////////////////////////////////////////
    // 🔥 RIGHT SIDE PRIORITY QUEUE PANEL
    ////////////////////////////////////////////////////////////

    const auto& pqState =
        app->getAnimationEngine().getPriorityQueueState();

    if (!pqState.empty())
    {
        ImGui::SetNextWindowPos(ImVec2(
            ImGui::GetIO().DisplaySize.x - 300,
            20));

        ImGui::SetNextWindowSize(ImVec2(280, 400));

        ImGui::Begin("Priority Queue (Min-Heap)");

        ImGui::Text("Current PQ State");
        ImGui::Separator();

        for (size_t i = 0; i < pqState.size(); ++i)
        {
            const auto& entry = pqState[i];

            // Highlight front element
            if (i == 0)
                ImGui::PushStyleColor(ImGuiCol_Text,
                                      IM_COL32(255, 200, 0, 255));

            ImGui::Text("Node: %d   Dist: %d",
                        entry.node,
                        entry.distance);

            if (i == 0)
                ImGui::PopStyleColor();
        }

        ImGui::End();
    }
}

