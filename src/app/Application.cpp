// #include "Application.hpp"
// #include "../rendering/Renderer.hpp"
// #include "../ui/UILayer.hpp"

// #include <glad/glad.h>
// #define GLFW_INCLUDE_NONE
// #include <GLFW/glfw3.h>
// #include <iostream>
// #include "../algorithms/Dijkstra.hpp"



// ////////////////////////////////////////////////////////////
// // Constructor / Destructor
// ////////////////////////////////////////////////////////////

// Application::Application()
//     : state(AppState::MatrixInput),
//       running(true)
// {
// }

// Application::~Application()
// {
// }

// ////////////////////////////////////////////////////////////
// // Initialization
// ////////////////////////////////////////////////////////////

// bool Application::init()
// {
//     if (!glfwInit())
//     {
//         std::cout << "GLFW initialization failed\n";
//         return false;
//     }

//     glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
//     glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
//     glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

//     GLFWwindow* window =
//         glfwCreateWindow(1200, 800, "Graph Simulator Pro", nullptr, nullptr);

//     if (!window)
//     {
//         std::cout << "Window creation failed\n";
//         return false;
//     }

//     glfwMakeContextCurrent(window);

//     if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
//     {
//         std::cout << "GLAD initialization failed\n";
//         return false;
//     }

//     renderer = std::make_unique<Renderer>(window);
//     uiLayer  = std::make_unique<UILayer>(window, this);

//     return true;
// }

// ////////////////////////////////////////////////////////////
// // Main Loop
// ////////////////////////////////////////////////////////////

// void Application::run()
// {
//     float lastTime = glfwGetTime();

//     while (running)
//     {
//         float currentTime = glfwGetTime();
//         float deltaTime = currentTime - lastTime;
//         lastTime = currentTime;

//         update(deltaTime);
//         render();

//         if (renderer->shouldClose())
//             running = false;
//     }
// }

// ////////////////////////////////////////////////////////////
// // Update Logic
// ////////////////////////////////////////////////////////////

// void Application::update(float deltaTime)
// {
//     renderer->pollEvents();

//     if (state == AppState::Simulation)
//     {
//         animationEngine.update(deltaTime);
//     }

//     uiLayer->update(state);
// }

// ////////////////////////////////////////////////////////////
// // Render Logic
// ////////////////////////////////////////////////////////////

// void Application::render()
// {
//     renderer->beginFrame();

//     if (state == AppState::GraphView ||
//         state == AppState::ModeSelection ||
//         state == AppState::Simulation)
//     {
//         renderer->drawGraph( graph,
//     animationEngine.getNodeVisuals(),
//     animationEngine.getHighlightedEdges());

//     }

//     uiLayer->render();

//     renderer->endFrame();
// }

// ////////////////////////////////////////////////////////////
// // Shutdown
// ////////////////////////////////////////////////////////////

// void Application::shutdown()
// {
//     uiLayer.reset();
//     renderer.reset();
//     glfwTerminate();
// }

// ////////////////////////////////////////////////////////////
// // Graph Access
// ////////////////////////////////////////////////////////////

// Graph& Application::getGraph()
// {
//     return graph;
// }

// ////////////////////////////////////////////////////////////
// // State Control
// ////////////////////////////////////////////////////////////
// void Application::setState(AppState newState)
// {
//     state = newState;

//     // When entering GraphView or ModeSelection
//     // initialize animation engine with graph
//     if (state == AppState::GraphView ||
//         state == AppState::ModeSelection)
//     {
//         animationEngine.initialize(graph);
//     }
// }


// AppState Application::getState() const
// {
//     return state;
// }

// ////////////////////////////////////////////////////////////
// // Simulation Control
// ////////////////////////////////////////////////////////////

// void Application::setSteps(const std::vector<Step>& steps)
// {
//     currentSteps = steps;

//     animationEngine.initialize(graph);
//     animationEngine.loadTimeline(steps);

//     state = AppState::Simulation;
// }

// void Application::restartSimulation()
// {
//     animationEngine.initialize(graph);
//     animationEngine.loadTimeline(currentSteps);
// }



// #include "Application.hpp"
// #include "../rendering/Renderer.hpp"
// #include "../ui/UILayer.hpp"
// #include "../algorithms/BFS.hpp"
// #include "../algorithms/Dijkstra.hpp"

// #include <glad/glad.h>
// #define GLFW_INCLUDE_NONE
// #include <GLFW/glfw3.h>
// #include <iostream>

// ////////////////////////////////////////////////////////////
// // Constructor / Destructor
// ////////////////////////////////////////////////////////////

// Application::Application()
//     : state(AppState::MatrixInput),
//       running(true)
// {
// }

// Application::~Application()
// {
// }

// ////////////////////////////////////////////////////////////
// // Initialization
// ////////////////////////////////////////////////////////////

// bool Application::init()
// {
//     if (!glfwInit())
//     {
//         std::cout << "GLFW initialization failed\n";
//         return false;
//     }

//     glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
//     glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
//     glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

//     GLFWwindow* window =
//         glfwCreateWindow(1200, 800, "Graph Simulator Pro", nullptr, nullptr);

//     if (!window)
//     {
//         std::cout << "Window creation failed\n";
//         return false;
//     }

//     glfwMakeContextCurrent(window);

//     if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
//     {
//         std::cout << "GLAD initialization failed\n";
//         return false;
//     }

//     renderer = std::make_unique<Renderer>(window);
//     uiLayer  = std::make_unique<UILayer>(window, this);

//     return true;
// }

// ////////////////////////////////////////////////////////////
// // Main Loop
// ////////////////////////////////////////////////////////////

// void Application::run()
// {
//     float lastTime = glfwGetTime();

//     while (running)
//     {
//         float currentTime = glfwGetTime();
//         float deltaTime = currentTime - lastTime;
//         lastTime = currentTime;

//         update(deltaTime);
//         render();

//         if (renderer->shouldClose())
//             running = false;
//     }
// }

// ////////////////////////////////////////////////////////////
// // Update Logic
// ////////////////////////////////////////////////////////////

// void Application::update(float deltaTime)
// {
//     renderer->pollEvents();

//     if (state == AppState::Simulation)
//     {
//         animationEngine.update(deltaTime);
//     }

//     uiLayer->update(state);
// }

// ////////////////////////////////////////////////////////////
// // Render Logic
// ////////////////////////////////////////////////////////////

// void Application::render()
// {
//     renderer->beginFrame();

//     if (state == AppState::GraphView ||
//         state == AppState::ModeSelection ||
//         state == AppState::Simulation)
//     {
//         renderer->drawGraph(
//             graph,
//             animationEngine.getNodeVisuals(),
//             animationEngine.getHighlightedEdges()
//         );
//     }

//     uiLayer->render();
//     renderer->endFrame();
// }

// ////////////////////////////////////////////////////////////
// // Shutdown
// ////////////////////////////////////////////////////////////

// void Application::shutdown()
// {
//     uiLayer.reset();
//     renderer.reset();
//     glfwTerminate();
// }

// ////////////////////////////////////////////////////////////
// // Graph Access
// ////////////////////////////////////////////////////////////

// Graph& Application::getGraph()
// {
//     return graph;
// }

// ////////////////////////////////////////////////////////////
// // State Control
// ////////////////////////////////////////////////////////////

// void Application::setState(AppState newState)
// {
//     state = newState;

//     if (state == AppState::GraphView ||
//         state == AppState::ModeSelection)
//     {
//         animationEngine.initialize(graph);
//     }
// }

// AppState Application::getState() const
// {
//     return state;
// }

// ////////////////////////////////////////////////////////////
// // Algorithm Execution
// ////////////////////////////////////////////////////////////

// void Application::runTraversal(int source)
// {
//     BFS bfs;
//     auto steps = bfs.run(graph, source);

//     currentSteps = steps;

//     animationEngine.initialize(graph);
//     animationEngine.loadTimeline(steps);

//     state = AppState::Simulation;
// }


// void Application::runShortestPath(int source, int destination)
// {
//     Dijkstra dijkstra;
//     auto steps = dijkstra.run(graph, source, destination);

//     currentSteps = steps;

//     animationEngine.initialize(graph);
//     animationEngine.loadTimeline(steps);

//     state = AppState::Simulation;
// }


// void Application::startSimulation(const std::vector<Step>& steps)
// {
//     currentSteps = steps;

//     animationEngine.initialize(graph);
//     animationEngine.loadTimeline(steps);

//     state = AppState::Simulation;
// }

// ////////////////////////////////////////////////////////////
// // Simulation Control
// ////////////////////////////////////////////////////////////

// void Application::restartSimulation()
// {
//     animationEngine.initialize(graph);
//     animationEngine.loadTimeline(currentSteps);
// }





// #include "Application.hpp"
// #include "../rendering/Renderer.hpp"
// #include "../ui/UILayer.hpp"
// #include "../algorithms/BFS.hpp"
// #include "../algorithms/Dijkstra.hpp"
// #include "../algorithms/AlgorithmFactory.hpp"


// #include <glad/glad.h>
// #define GLFW_INCLUDE_NONE
// #include <GLFW/glfw3.h>
// #include <iostream>

// ////////////////////////////////////////////////////////////
// // Constructor / Destructor
// ////////////////////////////////////////////////////////////

// Application::Application()
//     : state(AppState::MatrixInput),
//       running(true)
// {
// }

// Application::~Application()
// {
// }

// ////////////////////////////////////////////////////////////
// // Initialization
// ////////////////////////////////////////////////////////////

// bool Application::init()
// {
//     if (!glfwInit())
//     {
//         std::cout << "GLFW initialization failed\n";
//         return false;
//     }

//     glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
//     glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
//     glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

//     GLFWwindow* window =
//         glfwCreateWindow(1200, 800, "Graph Simulator Pro", nullptr, nullptr);

//     if (!window)
//     {
//         std::cout << "Window creation failed\n";
//         return false;
//     }

//     glfwMakeContextCurrent(window);

//     if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
//     {
//         std::cout << "GLAD initialization failed\n";
//         return false;
//     }

//     renderer = std::make_unique<Renderer>(window);
//     uiLayer  = std::make_unique<UILayer>(window, this);

//     return true;
// }

// ////////////////////////////////////////////////////////////
// // Main Loop
// ////////////////////////////////////////////////////////////

// void Application::run()
// {
//     float lastTime = glfwGetTime();

//     while (running)
//     {
//         float currentTime = glfwGetTime();
//         float deltaTime = currentTime - lastTime;
//         lastTime = currentTime;

//         update(deltaTime);
//         render();

//         if (renderer->shouldClose())
//             running = false;
//     }
// }

// ////////////////////////////////////////////////////////////
// // Update Logic
// ////////////////////////////////////////////////////////////

// void Application::update(float deltaTime)
// {
//     renderer->pollEvents();

//     if (state == AppState::Simulation)
//     {
//         animationEngine.update(deltaTime);
//     }

//     uiLayer->update(state);
// }

// ////////////////////////////////////////////////////////////
// // Render Logic
// ////////////////////////////////////////////////////////////

// void Application::render()
// {
//     renderer->beginFrame();

//     if (state == AppState::GraphView ||
//         state == AppState::ModeSelection ||
//         state == AppState::Simulation)
//     {
//         renderer->drawGraph(
//             graph,
//             animationEngine.getNodeVisuals(),
//             animationEngine.getHighlightedEdges()
//         );
//     }

//     uiLayer->render();
//     renderer->endFrame();
// }

// ////////////////////////////////////////////////////////////
// // Shutdown
// ////////////////////////////////////////////////////////////

// void Application::shutdown()
// {
//     uiLayer.reset();
//     renderer.reset();
//     glfwTerminate();
// }

// ////////////////////////////////////////////////////////////
// // Graph Access
// ////////////////////////////////////////////////////////////

// Graph& Application::getGraph()
// {
//     return graph;
// }

// ////////////////////////////////////////////////////////////
// // State Control
// ////////////////////////////////////////////////////////////

// void Application::setState(AppState newState)
// {
//     state = newState;

//     if (state == AppState::GraphView ||
//         state == AppState::ModeSelection)
//     {
//         animationEngine.initialize(graph);
//     }
// }

// AppState Application::getState() const
// {
//     return state;
// }

// ////////////////////////////////////////////////////////////
// // Algorithm Execution
// ////////////////////////////////////////////////////////////

// void Application::runAlgorithm(AlgorithmType type,
//                                int source,
//                                int destination)
// {
//     auto algorithm = AlgorithmFactory::create(type);

//     if (!algorithm)
//         return;

//     auto steps = algorithm->run(graph, source, destination);

//     currentSteps = steps;

//     animationEngine.initialize(graph);
//     animationEngine.loadTimeline(currentSteps);

//     state = AppState::Simulation;
// }


// ////////////////////////////////////////////////////////////
// // Generic Simulation Starter
// ////////////////////////////////////////////////////////////

// void Application::startSimulation(const std::vector<Step>& steps)
// {
//     currentSteps = steps;

//     animationEngine.initialize(graph);
//     animationEngine.loadTimeline(currentSteps);

//     state = AppState::Simulation;
// }

// ////////////////////////////////////////////////////////////
// // Restart
// ////////////////////////////////////////////////////////////

// void Application::restartSimulation()
// {
//     animationEngine.initialize(graph);
//     animationEngine.loadTimeline(currentSteps);
// }




#include "Application.hpp"
#include "../rendering/Renderer.hpp"
#include "../ui/UILayer.hpp"
#include "../algorithms/AlgorithmFactory.hpp"

#include <glad/glad.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <iostream>

////////////////////////////////////////////////////////////
// Constructor / Destructor
////////////////////////////////////////////////////////////

Application::Application()
    : state(AppState::MatrixInput),
      running(true)
{
}

Application::~Application()
{
}

////////////////////////////////////////////////////////////
// Initialization
////////////////////////////////////////////////////////////

bool Application::init()
{
    if (!glfwInit())
    {
        std::cerr << "GLFW initialization failed\n";
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window =
        glfwCreateWindow(1200, 800, "Graph Simulator Pro", nullptr, nullptr);

    if (!window)
    {
        std::cerr << "Window creation failed\n";
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "GLAD initialization failed\n";
        glfwTerminate();
        return false;
    }

    renderer = std::make_unique<Renderer>(window);
    uiLayer  = std::make_unique<UILayer>(window, this);

    return true;
}

////////////////////////////////////////////////////////////
// Main Loop
////////////////////////////////////////////////////////////

void Application::run()
{
    float lastTime = glfwGetTime();

    while (running)
    {
        float currentTime = glfwGetTime();
        float deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        update(deltaTime);
        render();

        if (renderer->shouldClose())
            running = false;
    }

    shutdown();
}

////////////////////////////////////////////////////////////
// Update Logic
////////////////////////////////////////////////////////////

void Application::update(float deltaTime)
{
    renderer->pollEvents();

    if (state == AppState::Simulation)
    {
        animationEngine.update(deltaTime);
    }

    uiLayer->update(state);
}

////////////////////////////////////////////////////////////
// Render Logic
////////////////////////////////////////////////////////////

void Application::render()
{
    renderer->beginFrame();

    if (state == AppState::GraphView ||
        state == AppState::ModeSelection ||
        state == AppState::Simulation)
    {
        renderer->drawGraph(
            graph,
            animationEngine.getNodeVisuals(),
            animationEngine.getHighlightedEdges()
        );
    }

    uiLayer->render();
    renderer->endFrame();
}

////////////////////////////////////////////////////////////
// Shutdown
////////////////////////////////////////////////////////////

void Application::shutdown()
{
    uiLayer.reset();
    renderer.reset();
    glfwTerminate();
}

////////////////////////////////////////////////////////////
// Graph Access
////////////////////////////////////////////////////////////

Graph& Application::getGraph()
{
    return graph;
}

////////////////////////////////////////////////////////////
// State Control
////////////////////////////////////////////////////////////

void Application::setState(AppState newState)
{
    state = newState;

    if (state == AppState::GraphView ||
        state == AppState::ModeSelection)
    {
        animationEngine.initialize(graph);
    }
}

AppState Application::getState() const
{
    return state;
}

////////////////////////////////////////////////////////////
// Algorithm Execution (Centralized)
////////////////////////////////////////////////////////////

void Application::runAlgorithm(AlgorithmType type,
                               int source,
                               int destination)
{
    if (graph.size() == 0)
        return;

    auto algorithm = AlgorithmFactory::create(type);

    if (!algorithm)
    {
        std::cerr << "Algorithm creation failed\n";
        return;
    }

    // Reset animation before running
    animationEngine.reset();

    auto steps = algorithm->run(graph, source, destination);

    if (steps.empty())
    {
        std::cerr << "No steps generated by algorithm\n";
        return;
    }

    currentSteps = steps;

    animationEngine.initialize(graph);
    animationEngine.loadTimeline(currentSteps);

    state = AppState::Simulation;
}

////////////////////////////////////////////////////////////
// Generic Simulation Starter
////////////////////////////////////////////////////////////

void Application::startSimulation(const std::vector<Step>& steps)
{
    if (steps.empty())
        return;

    currentSteps = steps;

    animationEngine.initialize(graph);
    animationEngine.loadTimeline(currentSteps);

    state = AppState::Simulation;
}

////////////////////////////////////////////////////////////
// Restart Simulation
////////////////////////////////////////////////////////////

void Application::restartSimulation()
{
    if (currentSteps.empty())
        return;

    animationEngine.initialize(graph);
    animationEngine.loadTimeline(currentSteps);
}


void Application::setPlaybackSpeed(float speed)
{
    animationEngine.setSpeed(speed);
}



AnimationEngine& Application::getAnimationEngine()
{
    return animationEngine;
}

const AnimationEngine& Application::getAnimationEngine() const
{
    return animationEngine;
}
