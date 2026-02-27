#pragma once

#include <vector>
#include <cstddef>
#include <glm/glm.hpp>

#include "../core/Step.hpp"
#include "../core/Graph.hpp"

////////////////////////////////////////////////////////////
// Node Visual State
////////////////////////////////////////////////////////////

struct NodeVisual
{
    glm::vec3 currentColor;
    glm::vec3 targetColor;
    int distance = -1;
};

////////////////////////////////////////////////////////////
// Edge Highlight State
////////////////////////////////////////////////////////////

struct HighlightEdge
{
    int u;
    int v;
    float intensity = 1.0f;
    float thickness = 2.0f;
};

////////////////////////////////////////////////////////////
// 🔥 Priority Queue Entry
////////////////////////////////////////////////////////////

struct PQEntry
{
    int node;
    int distance;
};

////////////////////////////////////////////////////////////
// Animation Engine
////////////////////////////////////////////////////////////

class AnimationEngine
{
public:
    AnimationEngine();

    void initialize(const Graph& graph);
    void loadTimeline(const std::vector<Step>& steps);

    void update(float deltaTime);
    void setSpeed(float speed);

    const std::vector<NodeVisual>& getNodeVisuals() const;
    const std::vector<HighlightEdge>& getHighlightedEdges() const;

    // 🔥 PQ accessor
    const std::vector<PQEntry>& getPriorityQueueState() const;

    void reset();

private:
    void applyStep(const Step& step);
    bool validNode(int index) const;
    glm::vec3 computeDistanceColor(int distance) const;

private:
    std::vector<Step> timeline;
    size_t currentStepIndex = 0;

    float simulationTime = 0.0f;
    float speedMultiplier = 1.0f;

    std::vector<NodeVisual> nodeVisuals;
    std::vector<HighlightEdge> highlightedEdges;

    // 🔥 PQ visual state
    std::vector<PQEntry> priorityQueueState;
};
