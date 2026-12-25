import pandas as pd

d = pd.read_csv("results.csv")
cols = ["height", "avg_depth", "build_ms", "search_ms"]
t = d.groupby(["n", "dist", "tree"])[cols].agg(["mean", "std"]).round(3)
t.columns = [f"{a}_{b}" for a, b in t.columns]
table = t.reset_index().fillna("-").to_markdown(index=False)

with open("report/figures/table.md", "w", encoding="utf-8") as f:
    f.write("# So sánh BST và AVL (mean, std theo n, dist)\n\n")
    f.write(table + "\n")