#include "MaximumMatching.h"
#include <queue>

Answer MaximumMatching::FindMaximumMatching(const BipartiteGraph& graph)
{
    m_graph = &graph;
    m_size = graph.GetSize();
    m_pairX.assign(m_size, NIL);
    m_pairY.assign(m_size, NIL);
    m_distance.assign(m_size, INF);

    while (BuildAlternatingLayers())
    {
        for (int x = 0; x < m_size; ++x)
        {
            if (m_pairX[x] == NIL)
            {
                TryBuildNewPath(x);
            }
        }
    }

    Answer answer;

    for (int x = 0; x < m_size; ++x)
    {
        if (m_pairX[x] != NIL)
        {
            answer.emplace_back(x, m_pairX[x]);
        }
    }
    return answer;
}

bool MaximumMatching::BuildAlternatingLayers()
{
    std::queue<int> queue;

    for (int x = 0; x < m_size; ++x)
    {
        if (m_pairX[x] == NIL)
        {
            m_distance[x] = 0;
            queue.push(x);
        }
        else
        {
            m_distance[x] = INF;
        }
    }

    bool hasPath = false;

    while (!queue.empty())
    {
        int x = queue.front();
        queue.pop();
        
        for (int y : m_graph->GetAdjacentY(x))
        {
            int nextX = m_pairY[y];
            if (nextX == NIL)
            {
                hasPath = true;
            }
            else if (m_distance[nextX] == INF)
            {
                m_distance[nextX] = m_distance[x] + 1;
                queue.push(nextX);
            }
        }
    }
    return hasPath;
}

bool MaximumMatching::TryBuildNewPath(int x)
{
    for (int y : m_graph->GetAdjacentY(x))
    {
        int nextX = m_pairY[y];
        if (nextX == NIL || (m_distance[nextX] == m_distance[x] + 1 && TryBuildNewPath(nextX)))
        {
            m_pairX[x] = y;
            m_pairY[y] = x;
            return true;
        }
    }
    m_distance[x] = INF;
    return false;
}