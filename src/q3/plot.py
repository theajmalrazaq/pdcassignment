import csv
import os
import matplotlib.pyplot as plt


def load(metpath):
    rows = []
    infile = open(metpath, "r", newline="")
    reader = csv.reader(infile)
    next(reader)
    for row in reader:
        rows.append({
            "n": int(row[1]),
            "p": int(row[2]),
            "T_P": float(row[4]),
            "speedup": float(row[5]),
            "efficiency": float(row[6]),
            "overhead": float(row[8]),
        })
    infile.close()
    return rows


def label(n):
    exp = len(str(n)) - 1
    if n == 10**exp:
        return f"n = 10^{exp}"
    return f"n = {n:,d}"


def draw(ax, rows, metric, ylabel, title, ideal):
    nlist = []
    plist = []
    for r in rows:
        if r["n"] not in nlist:
            nlist.append(r["n"])
        if r["p"] not in plist:
            plist.append(r["p"])
    nlist.sort()
    plist.sort()

    for n in nlist:
        xs = []
        ys = []
        for p in plist:
            for r in rows:
                if r["n"] == n and r["p"] == p:
                    xs.append(p)
                    ys.append(r[metric])
        ax.plot(xs, ys, marker="o", linewidth=2, label=label(n))

    if ideal:
        ax.plot(plist, plist, linestyle="--", color="black", linewidth=1.5, label="Ideal Linear (S = p)")

    ax.set_title(title, fontweight="bold")
    ax.set_xlabel("Number of Processes (p)")
    ax.set_ylabel(ylabel)
    ax.set_xticks(plist)
    ax.grid(True, alpha=0.3)
    ax.legend()


def dashboard(metpath, figdir):
    os.makedirs(figdir, exist_ok=True)
    rows = load(metpath)

    specs = [
        ("T_P", "Execution Time (seconds)", "Execution Time vs. Processes (p)", False, "execution_time_vs_p.png"),
        ("speedup", "Speedup (S = T_S / T_P)", "Speedup vs. Processes (p)", True, "speedup_vs_p.png"),
        ("efficiency", "Efficiency (E = S / p)", "Parallel Efficiency vs. Processes (p)", False, "efficiency_vs_p.png"),
        ("overhead", "Total Overhead T_o (seconds)", "Total Overhead (T_o) vs. Processes (p)", False, "overhead_vs_p.png"),
    ]

    for item in specs:
        metric = item[0]
        ylabel = item[1]
        title = item[2]
        ideal = item[3]
        filename = item[4]
        fig, ax = plt.subplots(figsize=(7, 4.5), dpi=150)
        draw(ax, rows, metric, ylabel, title, ideal)
        fig.tight_layout()
        fig.savefig(os.path.join(figdir, filename))
        plt.close(fig)

    fig, axes = plt.subplots(2, 2, figsize=(13, 9), dpi=150)
    flat = [axes[0][0], axes[0][1], axes[1][0], axes[1][1]]
    for i in range(4):
        item = specs[i]
        draw(flat[i], rows, item[0], item[1], item[2], item[3])

    fig.suptitle("Parallel Performance Analysis: Sum of n Numbers", fontsize=14, fontweight="bold")
    fig.tight_layout(rect=[0, 0, 1, 0.96])
    fig.savefig(os.path.join(figdir, "dashboard.png"))
    plt.close(fig)

    print("Saved 5 plots to", figdir)
