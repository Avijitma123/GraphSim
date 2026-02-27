#pragma once

#include "IAlgorithm.hpp"

class BFS : public IAlgorithm
{
public:
    std::vector<Step> run(
        const Graph& graph,
        int source,
        int destination = -1
    ) override;
};
