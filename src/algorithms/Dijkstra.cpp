#include "Dijkstra.hpp"
#include <queue>
#include <limits>

////////////////////////////////////////////////////////////
// Public Interface (Required by IAlgorithm)
////////////////////////////////////////////////////////////

std::vector<Step> Dijkstra::run(
    const Graph& graph,
    int source,
    int destination)
{
    auto result = compute(graph, source, destination);

    // If destination not specified → return full tree
    if (destination < 0)
        return result.fullTree;

    // If destination specified → return path only
    return result.pathOnly;
}

////////////////////////////////////////////////////////////
// Internal Dijkstra Implementation
////////////////////////////////////////////////////////////

DijkstraResult Dijkstra::compute(
    const Graph& graph,
    int source,
    int destination)
{
    DijkstraResult result;

    int n = graph.size();
    if (n == 0)
        return result;

    if (source < 0 || source >= n)
        return result;

    std::vector<int> dist(n, std::numeric_limits<int>::max());
    std::vector<bool> visited(n, false);
    std::vector<int> parent(n, -1);

    using P = std::pair<int,int>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;

    float time = 0.0f;

    dist[source] = 0;
    pq.push({0, source});

    result.fullTree.push_back({
        ActionType::PushToPQ,
        source,
        -1,
        time
    });

    time += 0.5f;

    ////////////////////////////////////////////////////////////
    // MAIN LOOP
    ////////////////////////////////////////////////////////////

    while (!pq.empty())
    {
        auto [currentDist, u] = pq.top();
        pq.pop();

        result.fullTree.push_back({
            ActionType::PopFromPQ,
            u,
            -1,
            time
        });

        time += 0.5f;

        if (visited[u])
            continue;

        visited[u] = true;

        result.fullTree.push_back({
            ActionType::VisitNode,
            u,
            -1,
            time
        });

        time += 0.8f;

        if (destination >= 0 && u == destination)
            break;

        for (auto [v, weight] : graph.neighbors(u))
        {
            if (visited[v])
                continue;

            if (dist[u] + weight < dist[v])
            {
                dist[v] = dist[u] + weight;
                parent[v] = u;

                pq.push({dist[v], v});

                result.fullTree.push_back({
                    ActionType::PushToPQ,
                    v,
                    -1,
                    time
                });

                time += 0.5f;

                result.fullTree.push_back({
                    ActionType::RelaxEdge,
                    u,
                    v,
                    time
                });

                time += 0.6f;

                Step update;
                update.type = ActionType::UpdateDistance;
                update.u = v;
                update.distance = dist[v];
                update.timestamp = time;

                result.fullTree.push_back(update);

                time += 0.6f;
            }
        }
    }

    ////////////////////////////////////////////////////////////
    // BUILD PATH ONLY ANIMATION
    ////////////////////////////////////////////////////////////

    if (destination >= 0 &&
        destination < n &&
        dist[destination] != std::numeric_limits<int>::max())
    {
        int cur = destination;
        float pathTime = time;

        while (parent[cur] != -1)
        {
            Step s;
            s.type = ActionType::HighlightPath;
            s.u = parent[cur];
            s.v = cur;
            s.timestamp = pathTime;

            result.fullTree.push_back(s);
            result.pathOnly.push_back(s);

            pathTime += 0.6f;
            cur = parent[cur];
        }
    }

    return result;
}
