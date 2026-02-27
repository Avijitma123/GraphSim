#pragma once

#include <GLFW/glfw3.h>
#include <string>

enum class AppState;
class Application;

class UILayer
{
public:
    UILayer(GLFWwindow* window, Application* app);
    ~UILayer();

    void update(AppState& state);
    void render();

private:
    void renderMatrixInput(AppState& state);
    void renderModeSelection(AppState& state);
    void renderSimulationPanel(AppState& state);


private:
    GLFWwindow* window;
    Application* app;

   char matrixInputBuffer[4096] = {};

};
