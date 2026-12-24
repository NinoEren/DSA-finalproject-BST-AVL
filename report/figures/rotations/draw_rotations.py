import os
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Circle, Polygon

OUT = os.path.dirname(os.path.abspath(__file__))

# Nut: (nhan, chu thich, trai, phai, mat_can_bang). Cay con T: (ten, chieu cao).
def N(k, note, l=None, r=None, bad=False): return ("n", k, note, l, r, bad)
def T(name, h): return ("t", name, h)

def layout(t, depth, xs, pos):
    if t is None: return None
    if t[0] == "t":
        x = xs[0]; xs[0] += 1
    else:
        l = layout(t[3], depth + 1, xs, pos)
        if l is None: xs[0] += 0.6
        x_mid = xs[0]; xs[0] += 0.35
        r = layout(t[4], depth + 1, xs, pos)
        if r is None: xs[0] += 0.6
        x = (l + r) / 2 if l is not None and r is not None else x_mid
    pos[id(t)] = (x, -depth * 1.3)
    return x

def draw(ax, t, pos):
    x, y = pos[id(t)]
    if t[0] == "t":
        ax.add_patch(Polygon([(x, y + .3), (x - .5, y - .6), (x + .5, y - .6)],
                             fc="#eeeeee", ec="black", zorder=2))
        ax.text(x, y - .25, t[1], ha="center", va="center", fontsize=11, zorder=3)
        ax.text(x, y - .85, t[2], ha="center", va="center", fontsize=8, zorder=3)
        return
    _, k, note, l, r, bad = t
    for c in (l, r):
        if c is not None:
            cx, cy = pos[id(c)]
            ax.plot([x, cx], [y, cy + (.3 if c[0] == "t" else 0)], "k", lw=1, zorder=1)
            draw(ax, c, pos)
    ax.add_patch(Circle((x, y), .34, fc="#ffb3b3" if bad else "#cfe2ff", ec="black", zorder=4))
    ax.text(x, y, k, ha="center", va="center", fontsize=12, weight="bold", zorder=5)
    ax.text(x + .4, y + .3, note, ha="left", va="center", fontsize=8, zorder=5)

def figure(name, title, stages):
    fig, axes = plt.subplots(1, len(stages), figsize=(5.2 * len(stages), 4.8))
    for ax, (label, tree) in zip(axes, stages):
        pos = {}
        layout(tree, 0, [0], pos)
        draw(ax, tree, pos)
        xs, ys = zip(*pos.values())
        ax.set_xlim(min(xs) - .8, max(xs) + 2.2)
        ax.set_ylim(min(ys) - 1.2, .9)
        ax.set_aspect("equal"); ax.axis("off")
        ax.set_title(label, fontsize=11)
    fig.suptitle(title, fontsize=13, weight="bold")
    fig.tight_layout()
    fig.savefig(os.path.join(OUT, name), dpi=180)
    plt.close(fig)

a, b = "cao h", "cao h hoặc h−1"
# LL
figure("ll.png", "Ca LL: xoay phải tại z", [
    ("Trước", N("z", "h+3, bf=+2", N("y", "h+2, bf=+1", N("x", "h+1", T("T1", a), T("T2", b)), T("T3", a)), T("T4", a), True)),
    ("Sau xoay phải", N("y", "h+2, bf=0", N("x", "h+1", T("T1", a), T("T2", b)), N("z", "h+1", T("T3", a), T("T4", a))))])
# RR
figure("rr.png", "Ca RR: xoay trái tại z", [
    ("Trước", N("z", "h+3, bf=−2", T("T1", a), N("y", "h+2, bf=−1", T("T2", a), N("x", "h+1", T("T3", b), T("T4", a))), True)),
    ("Sau xoay trái", N("y", "h+2, bf=0", N("z", "h+1", T("T1", a), T("T2", a)), N("x", "h+1", T("T3", b), T("T4", a))))])
done = lambda l, r: N("x", "h+2, bf=0", N(l, "h+1", T("T1", a), T("T2", b)), N(r, "h+1", T("T3", b), T("T4", a)))
# LR
figure("lr.png", "Ca LR: xoay trái tại y, rồi xoay phải tại z", [
    ("Trước", N("z", "h+3, bf=+2", N("y", "h+2, bf=−1", T("T1", a), N("x", "h+1", T("T2", b), T("T3", b))), T("T4", a), True)),
    ("Sau xoay trái tại y", N("z", "h+3, bf=+2", N("x", "h+2", N("y", "h+1", T("T1", a), T("T2", b)), T("T3", b)), T("T4", a), True)),
    ("Sau xoay phải tại z", done("y", "z"))])
# RL
figure("rl.png", "Ca RL: xoay phải tại y, rồi xoay trái tại z", [
    ("Trước", N("z", "h+3, bf=−2", T("T1", a), N("y", "h+2, bf=+1", N("x", "h+1", T("T2", b), T("T3", b)), T("T4", a)), True)),
    ("Sau xoay phải tại y", N("z", "h+3, bf=−2", T("T1", a), N("x", "h+2", T("T2", b), N("y", "h+1", T("T3", b), T("T4", a))), True)),
    ("Sau xoay trái tại z", done("z", "y"))])
# Erase, bf(con) = 0 (vi du A8)
ten = lambda: N("10", "h=2, bf=0", N("5", "h=1"), N("15", "h=1"))
figure("erase_bf0.png", "Erase, bf(con) = 0: xoay đơn, chiều cao không giảm (A8)", [
    ("Trước khi xoá 30 (cao 3)", N("20", "h=3, bf=+1", ten(), N("30", "h=1"))),
    ("Sau khi xoá 30 (cao 3)", N("20", "h=3, bf=+2", ten(), None, True)),
    ("Sau xoay phải tại 20 (cao 3)", N("10", "h=3, bf=−1", N("5", "h=1"), N("20", "h=2, bf=+1", N("15", "h=1"), None)))])
