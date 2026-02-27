#pragma once

#include "IAlgorithm.hpp"
#include <vector>

class DFS : public IAlgorithm
{
public:
    std::vector<Step> run(const Graph& graph,
                          int source,
                          int destination = -1) override;

private:
    void dfsUtil(const Graph& graph,
                 int u,
                 std::vector<bool>& visited,
                 std::vector<Step>& steps,
                 float& time);
};
