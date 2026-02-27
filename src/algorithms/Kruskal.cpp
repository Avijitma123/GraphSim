#include "Kruskal.hpp"
#include <algorithm>

struct DSU
{
    std::vector<int> parent;

    DSU(int n) : parent(n)
    {
        for (int i = 0; i < n; i++)
            parent[i] = i;
    }

    int find(int x)
    {
        if (parent[x] == x)
            return x;
        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b)
    {
        parent[find(a)] = find(b);
    }
};

std::vector<Step> Kruskal::run(const Graph& graph,
                               int,
                               int)
{
    std::vector<Step> steps;

    int n = graph.size();
    std::vector<std::tuple<int,int,int>> edges;

    for (int u = 0; u < n; u++)
    {
        for (auto [v, w] : graph.neighbors(u))
        {
            if (u < v)
                edges.push_back({w, u, v});
        }
    }

    std::sort(edges.begin(), edges.end());

    DSU dsu(n);
    float time = 0.0f;

    for (auto [w, u, v] : edges)
    {
        if (dsu.find(u) != dsu.find(v))
        {
            dsu.unite(u, v);

            steps.push_back({
                ActionType::MarkMSTEdge,
                u,
                v,
                time
            });

            time += 0.6f;
        }
    }

    return steps;
}
