#include "AnimationEngine.hpp"
#include <algorithm>
#include <cmath>

////////////////////////////////////////////////////////////
// Constructor
////////////////////////////////////////////////////////////

AnimationEngine::AnimationEngine()
{
}

////////////////////////////////////////////////////////////
// Initialize visual state
////////////////////////////////////////////////////////////

void AnimationEngine::initialize(const Graph& graph)
{
    nodeVisuals.clear();
    nodeVisuals.resize(graph.size());

    for (auto& node : nodeVisuals)
    {
        node.currentColor = glm::vec3(0.2f, 0.8f, 1.0f);
        node.targetColor  = node.currentColor;
        node.distance     = -1;
    }

    highlightedEdges.clear();
    priorityQueueState.clear();   // 🔥 CLEAR PQ

    currentStepIndex = 0;
    simulationTime   = 0.0f;
}

////////////////////////////////////////////////////////////
// Load timeline
////////////////////////////////////////////////////////////

void AnimationEngine::loadTimeline(const std::vector<Step>& steps)
{
    timeline = steps;
    currentStepIndex = 0;
    simulationTime   = 0.0f;
}

////////////////////////////////////////////////////////////
// Update animation
////////////////////////////////////////////////////////////

void AnimationEngine::update(float deltaTime)
{
    simulationTime += deltaTime * speedMultiplier;

    while (currentStepIndex < timeline.size() &&
           simulationTime >= timeline[currentStepIndex].timestamp)
    {
        applyStep(timeline[currentStepIndex]);
        currentStepIndex++;
    }

    // Smooth node color interpolation
    for (auto& node : nodeVisuals)
    {
        glm::vec3 diff = node.targetColor - node.currentColor;
        node.currentColor += diff * 6.0f * deltaTime;

        if (glm::length(diff) < 0.001f)
            node.currentColor = node.targetColor;
    }

    // Fade only temporary edges (relax edges)
    for (auto& edge : highlightedEdges)
    {
        if (edge.thickness <= 3.0f)  // relax edges only
        {
            edge.intensity -= 1.5f * deltaTime;
            edge.intensity = std::max(0.0f, edge.intensity);
        }
    }
}

////////////////////////////////////////////////////////////
// Apply timeline step
////////////////////////////////////////////////////////////

void AnimationEngine::applyStep(const Step& step)
{
    switch (step.type)
    {
        ////////////////////////////////////////////////////////
        // VISIT NODE
        ////////////////////////////////////////////////////////

        case ActionType::VisitNode:
        {
            if (validNode(step.u))
            {
                nodeVisuals[step.u].targetColor =
                    glm::vec3(0.2f, 1.0f, 0.2f);
            }
            break;
        }

        ////////////////////////////////////////////////////////
        // RELAX EDGE (temporary)
        ////////////////////////////////////////////////////////

        case ActionType::RelaxEdge:
        {
            highlightedEdges.push_back({
                step.u,
                step.v,
                1.0f,
                3.0f
            });
            break;
        }

        ////////////////////////////////////////////////////////
        // UPDATE DISTANCE
        ////////////////////////////////////////////////////////

        case ActionType::UpdateDistance:
        {
            if (validNode(step.u))
            {
                nodeVisuals[step.u].distance = step.distance;
                nodeVisuals[step.u].targetColor =
                    computeDistanceColor(step.distance);
            }
            break;
        }

        ////////////////////////////////////////////////////////
        // SHORTEST PATH EDGE (permanent)
        ////////////////////////////////////////////////////////

        case ActionType::HighlightPath:
        {
            highlightedEdges.push_back({
                step.u,
                step.v,
                1.0f,
                6.0f
            });

            if (validNode(step.u))
                nodeVisuals[step.u].targetColor =
                    glm::vec3(1.0f, 0.8f, 0.2f);

            if (validNode(step.v))
                nodeVisuals[step.v].targetColor =
                    glm::vec3(1.0f, 0.8f, 0.2f);

            break;
        }

        ////////////////////////////////////////////////////////
        // PUSH TO PRIORITY QUEUE
        ////////////////////////////////////////////////////////

        case ActionType::PushToPQ:
        {
            priorityQueueState.push_back({
                step.u,
                step.distance
            });

            if (validNode(step.u))
            {
                nodeVisuals[step.u].targetColor =
                    glm::vec3(0.6f, 0.4f, 1.0f);
            }

            break;
        }

        ////////////////////////////////////////////////////////
        // POP FROM PRIORITY QUEUE
        ////////////////////////////////////////////////////////

        case ActionType::PopFromPQ:
        {
            if (!priorityQueueState.empty())
                priorityQueueState.erase(priorityQueueState.begin());

            if (validNode(step.u))
            {
                nodeVisuals[step.u].targetColor =
                    glm::vec3(1.0f, 0.3f, 0.3f);
            }

            break;
        }

        ////////////////////////////////////////////////////////
        // MST EDGE (permanent)
        ////////////////////////////////////////////////////////

        case ActionType::MarkMSTEdge:
        {
            highlightedEdges.push_back({
                step.u,
                step.v,
                1.0f,
                7.0f
            });
            break;
        }

        default:
            break;
    }
}

////////////////////////////////////////////////////////////
// Distance Gradient
////////////////////////////////////////////////////////////

glm::vec3 AnimationEngine::computeDistanceColor(int distance) const
{
    if (distance < 0)
        return glm::vec3(0.2f, 0.8f, 1.0f);

    float t = std::min(distance / 20.0f, 1.0f);

    return glm::vec3(t, 1.0f - t, 0.0f);
}

////////////////////////////////////////////////////////////
// Utility
////////////////////////////////////////////////////////////

bool AnimationEngine::validNode(int index) const
{
    return index >= 0 &&
           index < static_cast<int>(nodeVisuals.size());
}

////////////////////////////////////////////////////////////
// Accessors
////////////////////////////////////////////////////////////

const std::vector<NodeVisual>&
AnimationEngine::getNodeVisuals() const
{
    return nodeVisuals;
}

const std::vector<HighlightEdge>&
AnimationEngine::getHighlightedEdges() const
{
    return highlightedEdges;
}

const std::vector<PQEntry>&
AnimationEngine::getPriorityQueueState() const
{
    return priorityQueueState;
}

////////////////////////////////////////////////////////////
// Reset
////////////////////////////////////////////////////////////

void AnimationEngine::reset()
{
    currentStepIndex = 0;
    simulationTime   = 0.0f;

    highlightedEdges.clear();
    priorityQueueState.clear();

    for (auto& node : nodeVisuals)
    {
        node.currentColor = glm::vec3(0.2f, 0.8f, 1.0f);
        node.targetColor  = node.currentColor;
        node.distance     = -1;
    }
}

////////////////////////////////////////////////////////////
// Playback Speed
////////////////////////////////////////////////////////////

void AnimationEngine::setSpeed(float speed)
{
    speedMultiplier = std::max(0.1f, speed);
}
