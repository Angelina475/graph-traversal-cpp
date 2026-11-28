#include <iostream>
#include <fstream>
#include <filesystem>
#include <chrono>
#include <iomanip>
#include <vector>
#include <string>
#include <cstdlib>
#if defined(_WIN32)
#include <windows.h>
#endif
#include "graph.hpp"
#include "generators.hpp"
#include "traversals.hpp"
#include "benchmark.hpp"

namespace fs = std::filesystem;

template <typename Func>
double measureAverageTimeMs(Func&& fn, int warmup_runs = 3, int measured_runs = 20) {
    for (int i = 0; i < warmup_runs; ++i) {
        auto res = fn();
        volatile size_t sink = res.visited_count;
        (void)sink;
    }

    double total_ms = 0.0;
    for (int i = 0; i < measured_runs; ++i) {
        auto t0 = std::chrono::high_resolution_clock::now();
        auto res = fn();
        auto t1 = std::chrono::high_resolution_clock::now();
        volatile size_t sink = res.visited_count;
        (void)sink;
        total_ms += std::chrono::duration<double, std::milli>(t1 - t0).count();
    }
    return total_ms / measured_runs;
}

int runStackStressChild(int n) {
    auto edge_data = generateGraphEdges(GraphTopology::PathChain, n, 0.0, 42);
    auto lg = buildGraphFromEdges<ListGraph>(edge_data);
    auto res = runDFSRecursive(lg, 0, n - 1);
    return (res.visited_count == static_cast<size_t>(n)) ? 0 : 1;
}

int main(int argc, char* argv[]) {
#if defined(_WIN32)
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    if (argc == 3 && std::string(argv[1]) == "--stress-dfs") {
        return runStackStressChild(std::stoi(argv[2]));
    }

    fs::path out_dir = fs::exists("../results") ? "../results" : "results";
    fs::create_directories(out_dir);
    fs::path csv_path = out_dir / "benchmark_results.csv";

    std::ofstream csv(csv_path);
    csv << "Experiment,Topology,Vertices,Edges,Density,Representation,Algorithm,AvgTimeMs,Visited,PathLength,PeakMemMB,Status\n";
    csv << std::fixed << std::setprecision(4);

    // СЕРІЯ 1: Вплив щільності на випадкових графах (V = 10000)
    std::cout << "[1/3] Запуск Серії 1 (різна щільність, V = 10000)...\n";
    int n_dense_test = 10000;
    std::vector<double> densities = {0.005, 0.05, 0.25, 0.50, 0.90};

    for (double d : densities) {
        auto edge_data = generateGraphEdges(GraphTopology::RandomDensity, n_dense_test, d, 42);

        {
            auto lg = buildGraphFromEdges<ListGraph>(edge_data);
            auto path_bfs = runBFS(lg, 0, n_dense_test - 1);
            double t_bfs = measureAverageTimeMs([&]() { return runBFS(lg, 0, -1); });

            auto path_dfs_i = runDFSIterative(lg, 0, n_dense_test - 1);
            double t_dfs_i = measureAverageTimeMs([&]() { return runDFSIterative(lg, 0, -1); });

            auto path_dfs_r = runDFSRecursive(lg, 0, n_dense_test - 1);
            double t_dfs_r = measureAverageTimeMs([&]() { return runDFSRecursive(lg, 0, -1); });

            double mem = getPeakMemoryMB();
            csv << "DensityTest,RandomDensity," << n_dense_test << "," << lg.edges() << ","
                << edge_data.actual_density << ",ListGraph,BFS," << t_bfs << ","
                << path_bfs.visited_count << "," << path_bfs.path_length << "," << mem << ",OK\n";

            csv << "DensityTest,RandomDensity," << n_dense_test << "," << lg.edges() << ","
                << edge_data.actual_density << ",ListGraph,DFS_Iterative," << t_dfs_i << ","
                << path_dfs_i.visited_count << "," << path_dfs_i.path_length << "," << mem << ",OK\n";

            csv << "DensityTest,RandomDensity," << n_dense_test << "," << lg.edges() << ","
                << edge_data.actual_density << ",ListGraph,DFS_Recursive," << t_dfs_r << ","
                << path_dfs_r.visited_count << "," << path_dfs_r.path_length << "," << mem << ",OK\n";
        }

        {
            auto mg = buildGraphFromEdges<MatrixGraph>(edge_data);
            auto path_bfs = runBFS(mg, 0, n_dense_test - 1);
            double t_bfs = measureAverageTimeMs([&]() { return runBFS(mg, 0, -1); });

            auto path_dfs_i = runDFSIterative(mg, 0, n_dense_test - 1);
            double t_dfs_i = measureAverageTimeMs([&]() { return runDFSIterative(mg, 0, -1); });

            auto path_dfs_r = runDFSRecursive(mg, 0, n_dense_test - 1);
            double t_dfs_r = measureAverageTimeMs([&]() { return runDFSRecursive(mg, 0, -1); });

            double mem = getPeakMemoryMB();
            csv << "DensityTest,RandomDensity," << n_dense_test << "," << mg.edges() << ","
                << edge_data.actual_density << ",MatrixGraph,BFS," << t_bfs << ","
                << path_bfs.visited_count << "," << path_bfs.path_length << "," << mem << ",OK\n";

            csv << "DensityTest,RandomDensity," << n_dense_test << "," << mg.edges() << ","
                << edge_data.actual_density << ",MatrixGraph,DFS_Iterative," << t_dfs_i << ","
                << path_dfs_i.visited_count << "," << path_dfs_i.path_length << "," << mem << ",OK\n";

            csv << "DensityTest,RandomDensity," << n_dense_test << "," << mg.edges() << ","
                << edge_data.actual_density << ",MatrixGraph,DFS_Recursive," << t_dfs_r << ","
                << path_dfs_r.visited_count << "," << path_dfs_r.path_length << "," << mem << ",OK\n";
        }
    }

    // СЕРІЯ 2: Порівняння топологій та оптимальності шляхів
    std::cout << "[2/3] Запуск Серії 2 (топології графів та довжина шляхів)...\n";
    std::vector<std::pair<GraphTopology, int>> topologies = {
        {GraphTopology::Tree, 10000},
        {GraphTopology::Grid, 10000},
        {GraphTopology::ScaleFree, 10000},
        {GraphTopology::Complete, 5000},
        {GraphTopology::PathChain, 10000},
    };

    for (auto [topo, n] : topologies) {
        auto edge_data = generateGraphEdges(topo, n, 1.0, 42);
        int actual_n = edge_data.num_vertices;

        auto lg = buildGraphFromEdges<ListGraph>(edge_data);
        auto res_bfs = runBFS(lg, 0, actual_n - 1);
        double t_bfs = measureAverageTimeMs([&]() { return runBFS(lg, 0, -1); });

        auto res_dfs = runDFSIterative(lg, 0, actual_n - 1);
        double t_dfs = measureAverageTimeMs([&]() { return runDFSIterative(lg, 0, -1); });

        csv << "TopologyTest," << edge_data.topology_name << "," << actual_n << "," << lg.edges() << ","
            << edge_data.actual_density << ",ListGraph,BFS," << t_bfs << ","
            << res_bfs.visited_count << "," << res_bfs.path_length << "," << getPeakMemoryMB() << ",OK\n";

        csv << "TopologyTest," << edge_data.topology_name << "," << actual_n << "," << lg.edges() << ","
            << edge_data.actual_density << ",ListGraph,DFS_Iterative," << t_dfs << ","
            << res_dfs.visited_count << "," << res_dfs.path_length << "," << getPeakMemoryMB() << ",OK\n";

        auto mg = buildGraphFromEdges<MatrixGraph>(edge_data);
        double t_mg_bfs = measureAverageTimeMs([&]() { return runBFS(mg, 0, -1); });
        double t_mg_dfs = measureAverageTimeMs([&]() { return runDFSIterative(mg, 0, -1); });

        csv << "TopologyTest," << edge_data.topology_name << "," << actual_n << "," << mg.edges() << ","
            << edge_data.actual_density << ",MatrixGraph,BFS," << t_mg_bfs << ","
            << res_bfs.visited_count << "," << res_bfs.path_length << "," << getPeakMemoryMB() << ",OK\n";

        csv << "TopologyTest," << edge_data.topology_name << "," << actual_n << "," << mg.edges() << ","
            << edge_data.actual_density << ",MatrixGraph,DFS_Iterative," << t_mg_dfs << ","
            << res_dfs.visited_count << "," << res_dfs.path_length << "," << getPeakMemoryMB() << ",OK\n";
    }

    // СЕРІЯ 3: Масштабованість та стрес-тест переповнення стека рекурсивним DFS
    std::cout << "[3/3] Запуск Серії 3 (масштабованість та стрес-тест рекурсії)...\n";
    std::vector<int> chain_sizes = {10000, 20000, 100000, 250000};
    for (int n : chain_sizes) {
        auto edge_data = generateGraphEdges(GraphTopology::PathChain, n, 0.0, 42);
        auto lg = buildGraphFromEdges<ListGraph>(edge_data);

        double t_bfs = measureAverageTimeMs([&]() { return runBFS(lg, 0, -1); });
        double t_dfs_i = measureAverageTimeMs([&]() { return runDFSIterative(lg, 0, -1); });

        std::string cmd = "\"" + std::string(argv[0]) + "\" --stress-dfs " + std::to_string(n);
        int exit_code = std::system(cmd.c_str());
        std::string status = (exit_code == 0) ? "OK" : "STACK_OVERFLOW";
        double t_dfs_r = (exit_code == 0)
            ? measureAverageTimeMs([&]() { return runDFSRecursive(lg, 0, -1); })
            : -1.0;

        csv << "StressTest,PathChain," << n << "," << lg.edges() << ","
            << edge_data.actual_density << ",ListGraph,BFS," << t_bfs << ","
            << n << "," << (n - 1) << "," << getPeakMemoryMB() << ",OK\n";

        csv << "StressTest,PathChain," << n << "," << lg.edges() << ","
            << edge_data.actual_density << ",ListGraph,DFS_Iterative," << t_dfs_i << ","
            << n << "," << (n - 1) << "," << getPeakMemoryMB() << ",OK\n";

        csv << "StressTest,PathChain," << n << "," << lg.edges() << ","
            << edge_data.actual_density << ",ListGraph,DFS_Recursive," << t_dfs_r << ","
            << n << "," << (n - 1) << "," << getPeakMemoryMB() << "," << status << "\n";
    }

    std::cout << "Усі тести завершено! Дані збережено у " << csv_path.string() << "\n";
    return 0;
}