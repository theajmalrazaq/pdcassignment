import csv
import multiprocessing
import os
import time

from metrics import pipeline
from plot import dashboard


def serial(n):
    return sum(range(1, n + 1))


def worker(bounds):
    start = bounds[0]
    stop = bounds[1]
    return sum(range(start, stop))


def parallel(n, procs):
    chunk = n // procs
    tasks = []
    for i in range(procs):
        start = i * chunk + 1
        stop = (i + 1) * chunk + 1
        if i == procs - 1:
            stop = n + 1
        tasks.append((start, stop))

    ctx = multiprocessing.get_context("fork")
    pool = ctx.Pool(procs)
    parts = pool.map(worker, tasks)
    pool.close()
    pool.join()

    total = 0
    for val in parts:
        total += val
    return total


def benchmark(rawpath):
    sizes = [1000000, 10000000, 100000000]
    procslist = [1, 2, 4, 8]
    repeats = 5
    rows = []

    os.makedirs("results", exist_ok=True)
    print("Running sum of n numbers (5 runs each)...")

    for n in sizes:
        for run in range(1, repeats + 1):
            t0 = time.time()
            ans = serial(n)
            elapsed = time.time() - t0
            rows.append(["sum_of_n", n, 0, run, round(elapsed, 6)])
        print("n =", n, "serial done, sum =", ans)

        for p in procslist:
            for run in range(1, repeats + 1):
                t0 = time.time()
                ans = parallel(n, p)
                elapsed = time.time() - t0
                rows.append(["sum_of_n", n, p, run, round(elapsed, 6)])
            print("n =", n, "p =", p, "done, sum =", ans)

    outfile = open(rawpath, "w", newline="")
    writer = csv.writer(outfile)
    writer.writerow(["workload", "n", "p", "run", "time_sec"])
    for row in rows:
        writer.writerow(row)
    outfile.close()

    print("\nWrote raw timings to", rawpath)


def main():
    rawpath = "results/raw_timings.csv"
    metpath = "results/metrics.csv"
    figdir = "figures"

    benchmark(rawpath)
    pipeline(rawpath, metpath)
    dashboard(metpath, figdir)


main()
