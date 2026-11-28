#pragma once
#include <vector>
#include <cstdint>
#include <cstddef>
#include <stdexcept>
#include <algorithm>

struct Edge {
    int u;
    int v;
};

class ListGraph {
private:
    int num_vertices_;
    size_t num_edges_ = 0;
    std::vector<std::vector<int>> adj_;

public:
    explicit ListGraph(int n) : num_vertices_(n), adj_(n) {
        if (n <= 0) throw std::invalid_argument("Number of vertices must be positive");
    }

    void addUndirectedEdge(int u, int v) {
        if (u == v) return;
        adj_[u].push_back(v);
        adj_[v].push_back(u);
        ++num_edges_;
    }

    int vertices() const noexcept { return num_vertices_; }
    size_t edges() const noexcept { return num_edges_; }
    const std::vector<int>& neighbors(int u) const noexcept { return adj_[u]; }

    template <typename Func>
    void forEachNeighbor(int u, Func&& fn) const {
        for (int v : adj_[u]) {
            fn(v);
        }
    }

    template <typename Func>
    void forEachNeighborReverse(int u, Func&& fn) const {
        const auto& list = adj_[u];
        for (auto it = list.rbegin(); it != list.rend(); ++it) {
            fn(*it);
        }
    }
};

class MatrixGraph {
private:
    int num_vertices_;
    size_t num_edges_ = 0;
    std::vector<uint8_t> matrix_;

public:
    explicit MatrixGraph(int n)
        : num_vertices_(n), matrix_(static_cast<size_t>(n) * n, 0) {
        if (n <= 0) throw std::invalid_argument("Number of vertices must be positive");
    }

    void addUndirectedEdge(int u, int v) {
        if (u == v) return;
        size_t idx1 = static_cast<size_t>(u) * num_vertices_ + v;
        size_t idx2 = static_cast<size_t>(v) * num_vertices_ + u;
        if (matrix_[idx1] == 0) {
            matrix_[idx1] = 1;
            matrix_[idx2] = 1;
            ++num_edges_;
        }
    }

    int vertices() const noexcept { return num_vertices_; }
    size_t edges() const noexcept { return num_edges_; }

    template <typename Func>
    void forEachNeighbor(int u, Func&& fn) const {
        const uint8_t* row = matrix_.data() + static_cast<size_t>(u) * num_vertices_;
        for (int v = 0; v < num_vertices_; ++v) {
            if (row[v]) {
                fn(v);
            }
        }
    }

    template <typename Func>
    void forEachNeighborReverse(int u, Func&& fn) const {
        const uint8_t* row = matrix_.data() + static_cast<size_t>(u) * num_vertices_;
        for (int v = num_vertices_ - 1; v >= 0; --v) {
            if (row[v]) {
                fn(v);
            }
        }
    }
};