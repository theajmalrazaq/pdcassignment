import csv
import os
import statistics


def speedup(ts, tp):
    return ts / tp


def efficiency(s, p):
    return s / p


def cost(p, tp):
    return p * tp


def overhead(p, tp, ts):
    return p * tp - ts


def fraction(s, p):
    if p <= 1:
        return 0.0
    return (1.0 / s - 1.0 / p) / (1.0 - 1.0 / p)


def load(rawpath):
    groups = {}
    infile = open(rawpath, "r", newline="")
    reader = csv.reader(infile)
    next(reader)
    for row in reader:
        workload = row[0]
        n = int(row[1])
        p = int(row[2])
        t = float(row[4])
        key = (workload, n, p)
        if key not in groups:
            groups[key] = []
        groups[key].append(t)
    infile.close()

    medians = {}
    for key in groups:
        medians[key] = statistics.median(groups[key])
    return medians


def compute(rawpath):
    medians = load(rawpath)
    baselines = {}
    nlist = []
    plist = []
    workload = ""

    for key in medians:
        workload = key[0]
        n = key[1]
        p = key[2]
        if n not in nlist:
            nlist.append(n)
        if p == 0:
            baselines[n] = medians[key]
        else:
            if p not in plist:
                plist.append(p)

    nlist.sort()
    plist.sort()

    records = []
    for n in nlist:
        if n in baselines:
            ts = baselines[n]
        else:
            ts = medians[(workload, n, 1)]
        for p in plist:
            tp = medians[(workload, n, p)]
            s = speedup(ts, tp)
            e = efficiency(s, p)
            c = cost(p, tp)
            o = overhead(p, tp, ts)
            f = fraction(s, p)
            records.append({
                "workload": workload,
                "n": n,
                "p": p,
                "T_S": round(ts, 6),
                "T_P": round(tp, 6),
                "speedup": round(s, 4),
                "efficiency": round(e, 4),
                "cost": round(c, 6),
                "overhead": round(o, 6),
                "serial_fraction": round(f, 4),
            })

    return records


def save(records, metpath):
    os.makedirs("results", exist_ok=True)
    outfile = open(metpath, "w", newline="")
    writer = csv.writer(outfile)
    writer.writerow([
        "workload",
        "n",
        "p",
        "T_S",
        "T_P",
        "speedup",
        "efficiency",
        "cost",
        "overhead",
        "serial_fraction",
    ])
    for r in records:
        writer.writerow([
            r["workload"],
            r["n"],
            r["p"],
            r["T_S"],
            r["T_P"],
            r["speedup"],
            r["efficiency"],
            r["cost"],
            r["overhead"],
            r["serial_fraction"],
        ])
    outfile.close()


def display(records):
    header = (
        f"{'n':>11} | {'p':>2} | {'T_S (s)':>9} | {'T_P (s)':>9} | "
        f"{'Speedup':>8} | {'Eff (E)':>8} | {'Cost (C)':>9} | "
        f"{'T_o (s)':>9} | {'f (Amdahl)':>10}"
    )
    sep = "-" * len(header)
    print("\nResults (median of 5 runs)")
    print(sep)
    print(header)
    print(sep)
    for r in records:
        print(
            f"{r['n']:>11,d} | {r['p']:>2d} | "
            f"{r['T_S']:>9.5f} | {r['T_P']:>9.5f} | "
            f"{r['speedup']:>8.3f} | {r['efficiency']:>8.3f} | "
            f"{r['cost']:>9.5f} | {r['overhead']:>9.5f} | "
            f"{r['serial_fraction']:>10.4f}"
        )
    print(sep)


def isoefficiency(records, target):
    maxval = 0
    for r in records:
        if r["n"] > maxval:
            maxval = r["n"]

    subset = []
    for r in records:
        if r["n"] == maxval:
            subset.append(r)

    if len(subset) == 0:
        return

    ref = subset[0]
    rate = ref["n"] / ref["T_S"]
    factor = target / (1.0 - target)

    print(f"\nProblem size needed to keep E >= {target:.1f}:")
    print(f"Serial rate at n={ref['n']:,d}: {rate:,.0f} items/s")
    for r in subset:
        o = r["overhead"]
        if o < 0.0:
            o = 0.0
        req = int(factor * o * rate)
        if req < 1:
            req = 1
        status = "ok" if r["efficiency"] >= target else "too small"
        print(
            f"p={r['p']}: E={r['efficiency']:.3f} ({status}), "
            f"T_o={o:.4f}s, need n ~ {req:,d}"
        )


def pipeline(rawpath, metpath):
    records = compute(rawpath)
    save(records, metpath)
    display(records)
    isoefficiency(records, 0.6)
    print("\nWrote metrics to", metpath)
    return records
