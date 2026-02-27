#include "TopologicalSort.hpp"
#include <queue>

std::vector<Step> TopologicalSort::run(const Graph& graph,
                                       int,
                                       int)
{
    std::vector<Step> steps;

    int n = graph.size();
    std::vector<int> indegree(n, 0);

    for (int u = 0; u < n; u++)
        for (auto [v, w] : graph.neighbors(u))
            indegree[v]++;

    std::queue<int> q;

    for (int i = 0; i < n; i++)
        if (indegree[i] == 0)
            q.push(i);

    float time = 0.0f;

    while (!q.empty())
    {
        int u = q.front();
        q.pop();

        steps.push_back({ActionType::VisitNode, u, -1, time});
        time += 0.8f;

        for (auto [v, w] : graph.neighbors(u))
        {
            indegree[v]--;
            if (indegree[v] == 0)
                q.push(v);
        }
    }

    return steps;
}
