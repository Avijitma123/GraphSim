#pragma once

#include <memory>
#include <vector>

#include "../core/Graph.hpp"
#include "../core/Step.hpp"
#include "../animation/AnimationEngine.hpp"
#include "../core/AlgorithmType.hpp"

class Renderer;
class UILayer;

////////////////////////////////////////////////////////////
// Application States
////////////////////////////////////////////////////////////

enum class AppState
{
    MatrixInput,
    GraphView,
    ModeSelection,
    Simulation
};

////////////////////////////////////////////////////////////
// Application Class
////////////////////////////////////////////////////////////

class Application
{
public:
    Application();
    ~Application();

    bool init();
    void run();
    void shutdown();

    void runAlgorithm(AlgorithmType type,
                  int source,
                  int destination = -1);


    void startSimulation(const std::vector<Step>& steps);
    void setPlaybackSpeed(float speed);

    // 🔥 Expose animation engine (read-only)
    AnimationEngine& getAnimationEngine();
    const AnimationEngine& getAnimationEngine() const;



    // ===== Graph Access =====
    Graph& getGraph();

    // ===== State Control =====
    void setState(AppState newState);
    AppState getState() const;

    // ===== Simulation Control =====
    void setSteps(const std::vector<Step>& steps);
    void restartSimulation();

private:
    void update(float deltaTime);
    void render();

private:
    ////////////////////////////////////////////////////////////
    // Core State
    ////////////////////////////////////////////////////////////

    AppState state;
    bool running;

    ////////////////////////////////////////////////////////////
    // Systems
    ////////////////////////////////////////////////////////////

    std::unique_ptr<Renderer> renderer;
    std::unique_ptr<UILayer> uiLayer;

    ////////////////////////////////////////////////////////////
    // Graph + Simulation
    ////////////////////////////////////////////////////////////

    Graph graph;
    std::vector<Step> currentSteps;

    AnimationEngine animationEngine;
};
