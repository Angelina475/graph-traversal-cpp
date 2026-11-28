#pragma once
#include "graph.hpp"
#include <vector>
#include <cstdint>
#include <string>

enum class GraphTopology {
    Tree,
    PathChain,
    Grid,
    RandomDensity,
    Complete,
    ScaleFree
};

struct GeneratedEdgeList {
    int num_vertices;
    std::vector<Edge> edges;
    std::string topology_name;
    double actual_density;
};

GeneratedEdgeList generateGraphEdges(GraphTopology type, int n, double density, uint32_t seed = 42);

template <typename GraphType>
GraphType buildGraphFromEdges(const GeneratedEdgeList& data) {
    GraphType g(data.num_vertices);
    for (const auto& e : data.edges) {
        g.addUndirectedEdge(e.u, e.v);
    }
    return g;
}