"""Vẽ cây từ output của test_handtrace (hình do máy vẽ, KHÔNG phải bản tính tay).
Dùng: draw_traces.py <file output của test_handtrace>"""
import re, sys, math
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

def parse(s):
    i = 0
    def node():
        nonlocal i
        m = re.compile(r"\s*(\.|-?\d+)").match(s, i)
        i = m.end()
        if m[1] == ".":
            return None
        left = right = None
        if i < len(s) and s[i] == "(":
            i += 1; left = node(); i += 1; right = node(); i += 1
        return (m[1], left, right)
    return node()

def draw(ax, t):
    x = 0
    def walk(n, d):
        nonlocal x
        if n is None:
            return None
        left = walk(n[1], d + 1)
        pos = (x, -d); x += 1
        right = walk(n[2], d + 1)
        for c in (left, right):
            if c:
                ax.plot([pos[0], c[0]], [pos[1], c[1]], "k-", lw=1, zorder=1)
        ax.text(*pos, n[0], ha="center", va="center", zorder=2,
                bbox=dict(boxstyle="circle", fc="white"))
        return pos
    walk(t, 0)
    ax.set_xlim(-1, max(x, 4)); ax.set_ylim(-3.5, 0.5); ax.axis("off")

cases = {}
for line in open(sys.argv[1], encoding="utf-8-sig"):
    line = line.strip()
    if m := re.match(r"== (\w+) ==", line):
        name = m[1]; cases[name] = []
    elif m := re.match(r"((?:insert|erase) -?\d+): (.+)", line):
        cases[name].append((m[1], parse(m[2])))

for name, steps in cases.items():
    cols = 3
    rows = math.ceil(len(steps) / cols)
    fig, axes = plt.subplots(rows, cols, figsize=(10, 2.6 * rows), squeeze=False)
    for ax in axes.flat:
        ax.axis("off")
    for ax, (op, tree) in zip(axes.flat, steps):
        draw(ax, tree); ax.set_title(op)
    fig.suptitle(f"{name} (vẽ bằng script từ output chương trình)")
    fig.tight_layout()
    fig.savefig(f"report/figures/trace_{name}.png", dpi=120)
    plt.close(fig)
