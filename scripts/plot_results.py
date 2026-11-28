import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv(
    "../results/benchmark.csv"
)

for algorithm in df["Algorithm"].unique():

    subset = df[
        df["Algorithm"]
        == algorithm
    ]

    plt.plot(
        subset["Vertices"],
        subset["TimeMs"],
        label=algorithm
    )

plt.xlabel("Vertices")
plt.ylabel("Time (ms)")
plt.legend()

plt.savefig(
    "../results/bfs_vs_dfs_time.png"
)

plt.show()