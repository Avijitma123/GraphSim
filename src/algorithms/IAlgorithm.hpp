#pragma once

#include "../core/Graph.hpp"
#include "../core/Step.hpp"
#include <vector>

class IAlgorithm
{
public:
    virtual ~IAlgorithm() = default;

    virtual std::vector<Step> run(
        const Graph& graph,
        int source,
        int destination = -1
    ) = 0;
};
