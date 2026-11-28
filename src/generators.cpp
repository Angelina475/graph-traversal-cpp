#include "generators.hpp"
#include <random>
#include <cmath>
#include <unordered_set>

namespace {
double computeDensity(int n, size_t m) {
    if (n <= 1) return 0.0;
    double max_edges = static_cast<double>(n) * (n - 1) / 2.0;
    return static_cast<double>(m) / max_edges;
}
}

GeneratedEdgeList generateGraphEdges(GraphTopology type, int n, double density, uint32_t seed) {
    std::mt19937 rng(seed);
    GeneratedEdgeList result;
    result.num_vertices = n;

    switch (type) {
        case GraphTopology::Tree: {
            result.topology_name = "Tree";
            result.edges.reserve(n - 1);
            for (int i = 1; i < n; ++i) {
                std::uniform_int_distribution<int> dist(0, i - 1);
                result.edges.push_back({dist(rng), i});
            }
            break;
        }
        case GraphTopology::PathChain: {
            result.topology_name = "PathChain";
            result.edges.reserve(n - 1);
            for (int i = 1; i < n; ++i) {
                result.edges.push_back({i - 1, i});
            }
            break;
        }
        case GraphTopology::Grid: {
            result.topology_name = "Grid";
            int rows = static_cast<int>(std::sqrt(n));
            int cols = n / rows;
            result.num_vertices = rows * cols;
            result.edges.reserve(2 * rows * cols);
            for (int r = 0; r < rows; ++r) {
                for (int c = 0; c < cols; ++c) {
                    int u = r * cols + c;
                    if (c + 1 < cols) result.edges.push_back({u, u + 1});
                    if (r + 1 < rows) result.edges.push_back({u, u + cols});
                }
            }
            break;
        }
        case GraphTopology::RandomDensity: {
            result.topology_name = "RandomDensity";
            if (density <= 0.0) break;
            if (density >= 1.0) {
                return generateGraphEdges(GraphTopology::Complete, n, 1.0, seed);
            }
            std::geometric_distribution<size_t> geo(density);
            size_t max_pairs = static_cast<size_t>(n) * (n - 1) / 2;
            size_t idx = geo(rng);
            while (idx < max_pairs) {
                int u = static_cast<int>(n - 2 - std::floor(std::sqrt(-8.0 * idx + 4.0 * n * (n - 1) - 7) / 2.0 - 0.5));
                size_t row_start = static_cast<size_t>(u) * n - static_cast<size_t>(u) * (u + 1) / 2;
                int v = static_cast<int>(idx - row_start + u + 1);
                if (u >= 0 && v < n && u < v) {
                    result.edges.push_back({u, v});
                }
                idx += geo(rng) + 1;
            }
            break;
        }
        case GraphTopology::Complete: {
            result.topology_name = "Complete";
            result.edges.reserve(static_cast<size_t>(n) * (n - 1) / 2);
            for (int u = 0; u < n; ++u) {
                for (int v = u + 1; v < n; ++v) {
                    result.edges.push_back({u, v});
                }
            }
            break;
        }
        case GraphTopology::ScaleFree: {
            result.topology_name = "ScaleFree";
            int m0 = std::min(3, n);
            int m = std::min(3, m0);
            std::vector<int> degree_pool;
            degree_pool.reserve(n * m * 2);

            for (int u = 0; u < m0; ++u) {
                for (int v = u + 1; v < m0; ++v) {
                    result.edges.push_back({u, v});
                    degree_pool.push_back(u);
                    degree_pool.push_back(v);
                }
            }
            for (int v = m0; v < n; ++v) {
                std::unordered_set<int> chosen;
                while (static_cast<int>(chosen.size()) < m && !degree_pool.empty()) {
                    std::uniform_int_distribution<size_t> dist(0, degree_pool.size() - 1);
                    int target = degree_pool[dist(rng)];
                    if (chosen.insert(target).second) {
                        result.edges.push_back({v, target});
                    }
                }
                for (int target : chosen) {
                    degree_pool.push_back(v);
                    degree_pool.push_back(target);
                }
            }
            break;
        }
    }

    result.actual_density = computeDensity(result.num_vertices, result.edges.size());
    return result;
}