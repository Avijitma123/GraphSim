#pragma once

enum class ActionType
{
    VisitNode,
    RelaxEdge,
    UpdateDistance,
    HighlightPath,

    PushToPQ,
    PopFromPQ,

    MarkMSTEdge
};




struct Step
{
    ActionType type;
    int u;
    int v;
    float timestamp;

    int distance = -1;   // for UpdateDistance
};

