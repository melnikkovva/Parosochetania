#pragma once
#include <iostream>
#include <vector>

class BipartiteGraph
{
public:
    BipartiteGraph() = default;
    explicit BipartiteGraph(int n);
    explicit BipartiteGraph(const std::vector<std::vector<int>>& adjacencyMatrix);

    int GetSize() const;
    const std::vector<int>& GetAdjacentY(int x) const;
    void AddEdge(int x, int y);
    bool HasEdge(int x, int y) const;
    static BipartiteGraph ReadGraph(std::istream& in);

private:
    int m_size = 0;
    std::vector<std::vector<int>> m_adjacentY;
};