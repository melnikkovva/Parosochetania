#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "./MaximumMatching/MaximumMatching.h"
#include "./BipartiteGraph/BipartiteGraph.h"
#include <fstream>

std::vector<std::pair<int, int>> NormalizeAnswer(const Answer& answer) 
{
    Answer result;
    for (const auto& edge : answer) 
    {
        result.emplace_back(edge.first, edge.second);
    }
    std::sort(result.begin(), result.end());
    return result;
}

TEST_CASE("Hopcroft-Karp Tests") 
{
    MaximumMatching solver;
    
    SECTION("Disconnected graph") 
    {
        std::ifstream input("test_files/test_disconnected.txt");
        BipartiteGraph graph = BipartiteGraph::ReadGraph(input);
        input.close();
        
        Answer matching = solver.FindMaximumMatching(graph);
        
        Answer expected = {{0, 0}, {1, 1}, {2, 2}, {3, 3}};
        REQUIRE(NormalizeAnswer(matching) == NormalizeAnswer(expected));
    }
    
    SECTION("One matching") 
    {
        std::ifstream input("test_files/test_single_edge.txt");
        BipartiteGraph graph = BipartiteGraph::ReadGraph(input);
        input.close();
        
        Answer matching = solver.FindMaximumMatching(graph);
        
        Answer expected = {{0, 0}};
        REQUIRE(NormalizeAnswer(matching) == NormalizeAnswer(expected));
    }
    
    SECTION("Graph with many matching") 
    {
        std::ifstream input("test_files/test_multiple_matchings.txt");
        BipartiteGraph graph = BipartiteGraph::ReadGraph(input);
        input.close();
        
        Answer matching = solver.FindMaximumMatching(graph);
        
        REQUIRE(matching.size() == 3);
        
        for (const auto& edge : matching) 
        {
            REQUIRE(graph.HasEdge(edge.first, edge.second) == true);
        }
        
        std::vector<bool> coveredX(3, false);
        for (const auto& edge : matching) 
        {
            coveredX[edge.first] = true;
        }
        for (int i = 0; i < 3; ++i) 
        {
            REQUIRE(coveredX[i] == true);
        }
    }
    
    SECTION("Full bipartite graph") 
    {
        std::ifstream input("test_files/test_complete.txt");
        BipartiteGraph graph = BipartiteGraph::ReadGraph(input);
        input.close();
        
        Answer matching = solver.FindMaximumMatching(graph);
        
        REQUIRE(matching.size() == 4);
        
        for (const auto& edge : matching) 
        {
            REQUIRE(graph.HasEdge(edge.first, edge.second) == true);
        }
        
        std::vector<bool> coveredX(4, false);
        for (const auto& edge : matching) 
        {
            coveredX[edge.first] = true;
        }
        for (int i = 0; i < 4; ++i) 
        {
            REQUIRE(coveredX[i] == true);
        }
    }
    
    SECTION("2 vertices and 1 edge") 
    {
        std::ifstream input("test_files/test_single_vertex.txt");
        BipartiteGraph graph = BipartiteGraph::ReadGraph(input);
        input.close();
        
        Answer matching = solver.FindMaximumMatching(graph);
        
        Answer expected = {{0, 0}};
        REQUIRE(NormalizeAnswer(matching) == NormalizeAnswer(expected));
    }
    
    SECTION("Zigzag with big m-path") 
    {
        std::ifstream input("test_files/test_zigzag.txt");
        BipartiteGraph graph = BipartiteGraph::ReadGraph(input);
        input.close();
        
        Answer matching = solver.FindMaximumMatching(graph);
        
        REQUIRE(matching.size() == 5);
        
        for (const auto& edge : matching) 
        {
            REQUIRE(graph.HasEdge(edge.first, edge.second) == true);
        }
    }

    SECTION("Empty graph") 
    {
        std::ifstream input("test_files/test_no_edges.txt");
        BipartiteGraph graph = BipartiteGraph::ReadGraph(input);
        input.close();
        
        Answer matching = solver.FindMaximumMatching(graph);
        
        REQUIRE(matching.size() == 0);
    }

    SECTION("From lection") {
        std::ifstream input("test_files/test_from_lection.txt");
        BipartiteGraph graph = BipartiteGraph::ReadGraph(input);
        input.close();
        
        Answer matching = solver.FindMaximumMatching(graph);
        
        Answer expected = { {0, 0}, {1, 6}, {2, 4}, {3, 3}, {4, 2}, {5, 1} };
        
        auto normMatching = NormalizeAnswer(matching);
        auto normExpected = NormalizeAnswer(expected);
        
        REQUIRE(normMatching.size() == normExpected.size());
        REQUIRE(normMatching == normExpected);
    }
}
