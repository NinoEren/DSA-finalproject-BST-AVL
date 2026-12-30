import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import pandas as pd

d = pd.read_csv("results.csv")
m = d.groupby(["dist", "tree", "n"])[["height", "avg_depth"]].mean()

for col, label, name in [("height", "Chiều cao", "height"),
                         ("avg_depth", "Độ sâu tìm kiếm TB", "avg_depth")]:
    fig, axes = plt.subplots(1, 2, figsize=(10, 4), sharey=True)
    for ax, dist, title in zip(axes, ["random", "sorted"],
                               ["Ngẫu nhiên (TB 10 seed)", "Sắp xếp tăng"]):
        for tree, marker in [("BST", "o"), ("AVL", "s")]:
            s = m.loc[(dist, tree), col]
            ax.plot(s.index, s.values, marker=marker, label=tree)
        ax.set(xscale="log", yscale="log", title=title, xlabel="n")
        ax.grid(True, which="both", alpha=0.3)
        ax.legend()
    axes[0].set_ylabel(label + " (trục log)")
    fig.tight_layout()
    fig.savefig(f"report/figures/{name}.png", dpi=150)
    plt.close(fig)
