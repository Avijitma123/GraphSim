#include "Graph.hpp"
#include <cmath>

Graph::Graph()
    : directed(false)
{
}

////////////////////////////////////////////////////////////
// Build Graph
////////////////////////////////////////////////////////////

void Graph::buildFromMatrix(const std::vector<std::vector<int>>& matrix)
{
    adjMatrix = matrix;
    buildAdjList();
    generateCircularLayout();   // you can later switch to tree layout
}

void Graph::clear()
{
    adjMatrix.clear();
    adjList.clear();
    nodePositions.clear();
}

int Graph::size() const
{
    return adjMatrix.size();
}

////////////////////////////////////////////////////////////
// Build Weighted Adjacency List
////////////////////////////////////////////////////////////

void Graph::buildAdjList()
{
    int n = adjMatrix.size();
    adjList.clear();
    adjList.resize(n);

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            int weight = adjMatrix[i][j];

            if (weight != 0)
            {
                adjList[i].push_back({ j, weight });
            }
        }
    }
}

////////////////////////////////////////////////////////////
// Circular Layout (Rendering)
////////////////////////////////////////////////////////////

void Graph::generateCircularLayout()
{
    int n = size();
    nodePositions.resize(n);

    float radius = 0.7f;

    for (int i = 0; i < n; i++)
    {
        float theta = 2.0f * 3.1415926f * i / n;

        float x = radius * std::cos(theta);
        float y = radius * std::sin(theta);

        nodePositions[i] = { x, y };
    }
}

////////////////////////////////////////////////////////////
// Accessors
////////////////////////////////////////////////////////////

const std::vector<std::pair<int,int>>& Graph::neighbors(int node) const
{
    return adjList[node];
}

bool Graph::isDirected() const
{
    return directed;
}

void Graph::setDirected(bool value)
{
    directed = value;
}

const std::vector<std::pair<float,float>>& Graph::positions() const
{
    return nodePositions;
}
