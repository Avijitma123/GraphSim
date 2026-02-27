#pragma once

#include "IAlgorithm.hpp"
#include <vector>

////////////////////////////////////////////////////////////
// Result Structure (Internal Use)
////////////////////////////////////////////////////////////

struct DijkstraResult
{
    std::vector<Step> fullTree;
    std::vector<Step> pathOnly;
};

////////////////////////////////////////////////////////////
// Dijkstra Algorithm
////////////////////////////////////////////////////////////

class Dijkstra : public IAlgorithm
{
public:
    std::vector<Step> run(
        const Graph& graph,
        int source,
        int destination = -1
    ) override;

private:
    DijkstraResult compute(
        const Graph& graph,
        int source,
        int destination
    );
};
