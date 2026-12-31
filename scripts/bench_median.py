import os, subprocess, sys
import pandas as pd

exe, commit = os.path.abspath(sys.argv[1]), sys.argv[2]
os.makedirs("build/runs", exist_ok=True)
runs = []
for i in range(10):
    extra = ["--avl-first"] if i % 2 else []
    subprocess.run([exe, "--commit", commit] + extra, cwd="build/runs", check=True)
    runs.append(pd.read_csv("build/runs/results.csv").assign(run=i))
raw = pd.concat(runs)
raw.to_csv("results_raw.csv", index=False)
how = {c: "first" for c in ["height", "avg_depth", "build_ms", "search_ms",
                            "rotations", "commit", "flags"]}
how["build_ms"] = how["search_ms"] = "median"
med = raw.groupby(["tree", "dist", "n", "seed"], sort=False).agg(how).reset_index()
med.to_csv("results.csv", index=False)