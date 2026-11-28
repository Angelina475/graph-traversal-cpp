#pragma once
#include <vector>
#include <queue>
#include <stack>
#include <cstdint>
#include <algorithm>

struct TraversalResult {
    size_t visited_count = 0;
    int path_length = -1;
    std::vector<int> path;
};

inline std::vector<int> reconstructPath(int start, int target, const std::vector<int>& parent) {
    if (target < 0 || (target != start && parent[target] == -1)) {
        return {};
    }
    std::vector<int> path;
    for (int curr = target; curr != -1; curr = parent[curr]) {
        path.push_back(curr);
    }
    std::reverse(path.begin(), path.end());
    return path;
}

template <typename GraphType>
TraversalResult runBFS(const GraphType& graph, int start, int target = -1) {
    int n = graph.vertices();
    std::vector<uint8_t> visited(n, 0);
    std::vector<int> parent(n, -1);
    std::queue<int> q;

    TraversalResult res;
    visited[start] = 1;
    q.push(start);
    ++res.visited_count;

    if (start == target) {
        res.path = {start};
        res.path_length = 0;
        return res;
    }

    bool found = false;
    while (!q.empty() && !found) {
        int u = q.front();
        q.pop();

        graph.forEachNeighbor(u, [&](int v) {
            if (!found && !visited[v]) {
                visited[v] = 1;
                parent[v] = u;
                ++res.visited_count;
                if (v == target) {
                    found = true;
                    return;
                }
                q.push(v);
            }
        });
    }

    if (target >= 0 && found) {
        res.path = reconstructPath(start, target, parent);
        res.path_length = static_cast<int>(res.path.size()) - 1;
    }
    return res;
}

template <typename GraphType>
TraversalResult runDFSIterative(const GraphType& graph, int start, int target = -1) {
    int n = graph.vertices();
    std::vector<uint8_t> visited(n, 0);
    std::vector<int> parent(n, -1);
    std::stack<int, std::vector<int>> st;

    TraversalResult res;
    st.push(start);

    bool found = false;
    while (!st.empty() && !found) {
        int u = st.top();
        st.pop();

        if (!visited[u]) {
            visited[u] = 1;
            ++res.visited_count;

            if (u == target) {
                found = true;
                break;
            }

            graph.forEachNeighborReverse(u, [&](int v) {
                if (!visited[v]) {
                    parent[v] = u;
                    st.push(v);
                }
            });
        }
    }

    if (target >= 0 && found) {
        res.path = reconstructPath(start, target, parent);
        res.path_length = static_cast<int>(res.path.size()) - 1;
    }
    return res;
}

namespace detail {
template <typename GraphType>
void dfsRecursiveStep(const GraphType& graph, int u, int target,
                      std::vector<uint8_t>& visited, std::vector<int>& parent,
                      size_t& visited_count, bool& found) {
    visited[u] = 1;
    ++visited_count;

    if (u == target) {
        found = true;
        return;
    }

    graph.forEachNeighbor(u, [&](int v) {
        if (!found && !visited[v]) {
            parent[v] = u;
            dfsRecursiveStep(graph, v, target, visited, parent, visited_count, found);
        }
    });
}
} // namespace detail

template <typename GraphType>
TraversalResult runDFSRecursive(const GraphType& graph, int start, int target = -1) {
    int n = graph.vertices();
    std::vector<uint8_t> visited(n, 0);
    std::vector<int> parent(n, -1);

    TraversalResult res;
    bool found = false;
    detail::dfsRecursiveStep(graph, start, target, visited, parent, res.visited_count, found);

    if (target >= 0 && found) {
        res.path = reconstructPath(start, target, parent);
        res.path_length = static_cast<int>(res.path.size()) - 1;
    }
    return res;
}