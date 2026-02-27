#include "BellmanFord.hpp"
#include <limits>

std::vector<Step> BellmanFord::run(const Graph& graph,int source,int)
{
    std::vector<Step> steps;

    int n = graph.size();
    if (source < 0 || source >= n)
        return steps;

    std::vector<int> dist(n, std::numeric_limits<int>::max());
    dist[source] = 0;

    float time = 0.0f;

    for (int i = 0; i < n - 1; i++)
    {
        for (int u = 0; u < n; u++)
        {
            for (auto [v, w] : graph.neighbors(u))
            {
                if (dist[u] != std::numeric_limits<int>::max() &&
                    dist[u] + w < dist[v])
                {
                    dist[v] = dist[u] + w;

                    steps.push_back({
                        ActionType::RelaxEdge,
                        u,
                        v,
                        time
                    });

                    time += 0.6f;

                    Step s;
                    s.type = ActionType::UpdateDistance;
                    s.u = v;
                    s.distance = dist[v];
                    s.timestamp = time;

                    steps.push_back(s);
                    time += 0.6f;
                }
            }
        }
    }

    return steps;
}
