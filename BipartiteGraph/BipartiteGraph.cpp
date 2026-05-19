#include "BipartiteGraph.h"
#include <algorithm>
#include <ctime>
#include <queue>
#include <random>
#include <stdexcept>
#include <utility>

BipartiteGraph::BipartiteGraph(int n) : m_size(n), m_adjacentY(n)
{
    if (n <= 0)
    {
        throw std::runtime_error("Size of graph must be positive");
    }
}

BipartiteGraph::BipartiteGraph(const std::vector<std::vector<int>>& adjacencyMatrix)
    : BipartiteGraph(static_cast<int>(adjacencyMatrix.size()))
{
    for (int i = 0; i < m_size; ++i)
    {
        if (static_cast<int>(adjacencyMatrix[i].size()) != m_size)
        {
            throw std::runtime_error("Matrix must have size n x n");
        }

        for (int j = 0; j < m_size; ++j)
        {
            if (adjacencyMatrix[i][j] != 0)
            {
                AddEdge(i, j);
            }
        }
    }
}

int BipartiteGraph::GetSize() const
{
    return m_size;
}

const std::vector<int>& BipartiteGraph::GetAdjacentY(int x) const
{
    if (x < 0 || x >= m_size)
    {
        throw std::out_of_range("X vertex index is out of range");
    }
    return m_adjacentY[x];
}

void BipartiteGraph::AddEdge(int x, int y)
{
    if (x < 0 || x >= m_size || y < 0 || y >= m_size)
    {
        throw std::out_of_range("Edge endpoint is out of range");
    }

    if (!HasEdge(x, y))
    {
        m_adjacentY[x].push_back(y);
    }
}

bool BipartiteGraph::HasEdge(int x, int y) const
{
    for (int currentY : m_adjacentY[x])
    {
        if (currentY == y)
        {
            return true;
        }
    }
    return false;
}

BipartiteGraph BipartiteGraph::ReadGraph(std::istream& in)
{
    int n;
    in >> n;

    if (!in)
    {
        throw std::runtime_error("Cannot read graph size");
    }

    if (n <= 0)
    {
        throw std::runtime_error("Graph size must be positive");
    }

    std::vector<std::vector<int>> matrix(n, std::vector<int>(n));

    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            in >> matrix[i][j];
            if (!in)
            {
                throw std::runtime_error("Cannot read adjacency matrix");
            }
            if (matrix[i][j] != 0 && matrix[i][j] != 1)
            {
                throw std::runtime_error("Matrix must contain only 0 and 1");
            }
        }
    }
    return BipartiteGraph(matrix);
}