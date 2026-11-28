import os
import pandas as pd
import matplotlib.pyplot as plt

csv_path = "results/benchmark_results.csv" if os.path.exists("results/benchmark_results.csv") else "../results/benchmark_results.csv"
out_dir = os.path.dirname(csv_path)

df = pd.read_csv(csv_path)
plt.rcParams["font.sans-serif"] = ["DejaVu Sans", "Arial"]
plt.rcParams["axes.unicode_minus"] = False

# 1. Графік впливу щільності графа (Серія 1)
density_df = df[df["Experiment"] == "DensityTest"]
if not density_df.empty:
    plt.figure(figsize=(9, 5.5))
    for (rep, algo), group in density_df.groupby(["Representation", "Algorithm"]):
        if algo in ["BFS", "DFS_Iterative"]:
            label = f"{algo} ({rep})"
            plt.plot(group["Density"], group["AvgTimeMs"], marker="o", linewidth=2, label=label)

    plt.title("Залежність часу обходу від щільності графа (V = 10 000)")
    plt.xlabel("Щільність графа (d)")
    plt.ylabel("Середній час виконання (мс)")
    plt.grid(True, linestyle="--", alpha=0.6)
    plt.legend()
    plt.tight_layout()
    plt.savefig(os.path.join(out_dir, "density_comparison.png"), dpi=300)
    plt.close()

# 2. Графік використання пікової пам'яті (ListGraph vs MatrixGraph)
if not density_df.empty:
    plt.figure(figsize=(8, 5))
    mem_summary = density_df.groupby(["Density", "Representation"])["PeakMemMB"].max().unstack()
    mem_summary.plot(kind="bar", ax=plt.gca(), width=0.75)
    plt.title("Споживання оперативної пам'яті (ListGraph та MatrixGraph)")
    plt.xlabel("Щільність графа (d)")
    plt.ylabel("Пікова пам'ять процесу (МБ)")
    plt.xticks(rotation=0)
    plt.grid(axis="y", linestyle="--", alpha=0.6)
    plt.tight_layout()
    plt.savefig(os.path.join(out_dir, "memory_usage.png"), dpi=300)
    plt.close()

# 3. Порівняння часу виконання на різних топологіях (Серія 2)
topo_df = df[(df["Experiment"] == "TopologyTest") & (df["Representation"] == "ListGraph")]
if not topo_df.empty:
    plt.figure(figsize=(8.5, 5))
    topo_pivot = topo_df.pivot(index="Topology", columns="Algorithm", values="AvgTimeMs")
    topo_pivot.plot(kind="bar", ax=plt.gca(), width=0.7)
    plt.title("Час обходу на графах різної топології (ListGraph)")
    plt.xlabel("Топологія графа")
    plt.ylabel("Середній час виконання (мс)")
    plt.xticks(rotation=0)
    plt.grid(axis="y", linestyle="--", alpha=0.6)
    plt.tight_layout()
    plt.savefig(os.path.join(out_dir, "topology_comparison.png"), dpi=300)
    plt.close()

print("Графіки успішно збережено у папку:", os.path.abspath(out_dir))