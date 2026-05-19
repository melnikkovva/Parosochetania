#pragma once
#include "./BipartiteGraph/BipartiteGraph.h"
#include <utility>
#include <vector>
#include <limits>

constexpr int NIL = -1;
constexpr int INF = std::numeric_limits<int>::max();

using Matching = std::pair<int, int>;
using Answer = std::vector<Matching>;

class MaximumMatching
{
public:
    Answer FindMaximumMatching(const BipartiteGraph& graph);

private:
    const BipartiteGraph* m_graph = nullptr;
    int m_size = 0;

    std::vector<int> m_pairX;
    std::vector<int> m_pairY;
    std::vector<int> m_distance;

    bool BuildAlternatingLayers();
    bool TryBuildNewPath(int x);
};