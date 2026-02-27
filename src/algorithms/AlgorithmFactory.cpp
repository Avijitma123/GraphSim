#include "AlgorithmFactory.hpp"

#include "BFS.hpp"
#include "DFS.hpp"
#include "Dijkstra.hpp"
#include "BellmanFord.hpp"
#include "Prim.hpp"
#include "Kruskal.hpp"
#include "TopologicalSort.hpp"

std::unique_ptr<IAlgorithm>
AlgorithmFactory::create(AlgorithmType type)
{
    switch(type)
    {
        case AlgorithmType::BFS:
            return std::make_unique<BFS>();

        case AlgorithmType::DFS:
            return std::make_unique<DFS>();

        case AlgorithmType::Dijkstra:
            return std::make_unique<Dijkstra>();

        case AlgorithmType::BellmanFord:
            return std::make_unique<BellmanFord>();

        case AlgorithmType::Prim:
            return std::make_unique<Prim>();

        case AlgorithmType::Kruskal:
            return std::make_unique<Kruskal>();

        case AlgorithmType::TopologicalSort:
            return std::make_unique<TopologicalSort>();

        default:
            return nullptr;
    }
}
