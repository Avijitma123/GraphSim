#include "Prim.hpp"
#include <queue>
#include <limits>

std::vector<Step> Prim::run(const Graph& graph,
                            int source,
                            int)
{
    std::vector<Step> steps;

    int n = graph.size();
    if (source < 0 || source >= n)
        return steps;

    std::vector<bool> inMST(n, false);
    std::vector<int> key(n, std::numeric_limits<int>::max());

    using P = std::pair<int,int>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;

    float time = 0.0f;

    key[source] = 0;
    pq.push({0, source});

    while (!pq.empty())
    {
        auto [w, u] = pq.top();
        pq.pop();

        if (inMST[u]) continue;
        inMST[u] = true;

        steps.push_back({ActionType::VisitNode, u, -1, time});
        time += 0.8f;

        for (auto [v, weight] : graph.neighbors(u))
        {
            if (!inMST[v] && weight < key[v])
            {
                key[v] = weight;
                pq.push({weight, v});

                steps.push_back({
                    ActionType::MarkMSTEdge,
                    u,
                    v,
                    time
                });

                time += 0.6f;
            }
        }
    }

    return steps;
}
