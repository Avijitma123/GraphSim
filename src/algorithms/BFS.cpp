#include "BFS.hpp"
#include <queue>

std::vector<Step> BFS::run(
    const Graph& graph,
    int source,
    int destination)
{
    std::vector<Step> steps;

    int n = graph.size();
    if (source < 0 || source >= n)
        return steps;

    std::vector<bool> visited(n, false);
    std::queue<int> q;

    float time = 0.0f;

    visited[source] = true;
    q.push(source);

    steps.push_back({ActionType::VisitNode, source, -1, time});
    time += 0.7f;

    while (!q.empty())
    {
        int u = q.front();
        q.pop();

        for (auto [v, weight] : graph.neighbors(u))
        {
            if (!visited[v])
            {
                visited[v] = true;
                q.push(v);

                steps.push_back({
                    ActionType::RelaxEdge,
                    u,
                    v,
                    time
                });

                time += 0.5f;

                steps.push_back({
                    ActionType::VisitNode,
                    v,
                    -1,
                    time
                });

                time += 0.7f;
            }
        }
    }

    return steps;
}
