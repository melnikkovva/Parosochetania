#include "./MaximumMatching/MaximumMatching.h"
#include "./BipartiteGraph/BipartiteGraph.h"
#include <fstream>
#include <iostream>

int main()
{
    std::ifstream input("big_test.txt");

    if (!input.is_open())
    {
        std::cout << "Cannot open input file\n";
        return 1;
    }

    try
    {
        BipartiteGraph graph = BipartiteGraph::ReadGraph(input);
        MaximumMatching solver;
        Answer matching = solver.FindMaximumMatching(graph);
        if (!matching.empty())
        {
            std::cout << "Matching: ";
            for (const Matching& edge : matching)
            {
                std::cout << edge.first + 1 << " " << edge.second + 1 << "\n";
            }
        }
        else
        {
            std::cout << "No matchings" << "\n";
        }
    }
    catch (...)
    {
        std::cout << "Error" << '\n';
        return 1;
    }
    return 0;
}