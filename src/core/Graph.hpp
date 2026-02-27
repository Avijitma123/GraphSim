#pragma once

#include <vector>
#include <utility>

class Graph
{
public:
    Graph();

    // Build graph from adjacency matrix
    void buildFromMatrix(const std::vector<std::vector<int>>& matrix);
    void clear();

    int size() const;

    // Return neighbors as (node, weight)
    const std::vector<std::pair<int,int>>& neighbors(int node) const;

    bool isDirected() const;
    void setDirected(bool value);

    // Layout positions (for rendering)
    const std::vector<std::pair<float,float>>& positions() const;

private:
    void buildAdjList();
    void generateCircularLayout();

private:
    bool directed = false;

    // Full weight matrix
    std::vector<std::vector<int>> adjMatrix;

    // Adjacency list: (neighbor, weight)
    std::vector<std::vector<std::pair<int,int>>> adjList;

    // Node positions for rendering
    std::vector<std::pair<float,float>> nodePositions;
};
