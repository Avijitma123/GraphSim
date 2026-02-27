#include "DFS.hpp"

std::vector<Step> DFS::run(const Graph& graph,
                           int source,
                           int)
{
    std::vector<Step> steps;

    int n = graph.size();
    if (source < 0 || source >= n)
        return steps;

    std::vector<bool> visited(n, false);
    float time = 0.0f;

    dfsUtil(graph, source, visited, steps, time);

    return steps;
}

void DFS::dfsUtil(const Graph& graph,
                  int u,
                  std::vector<bool>& visited,
                  std::vector<Step>& steps,
                  float& time)
{
    visited[u] = true;

    steps.push_back({ActionType::VisitNode, u, -1, time});
    time += 0.8f;

    for (auto [v, w] : graph.neighbors(u))
    {
        if (!visited[v])
        {
            steps.push_back({ActionType::RelaxEdge, u, v, time});
            time += 0.6f;

            dfsUtil(graph, v, visited, steps, time);
        }
    }
}
