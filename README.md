# PDC Assignment 5: Message-Passing and Parallel Performance Analyzer

## Overview
Code and benchmark results for PDC Assignment 5 (Chapter 6: Programming Using the Message-Passing Paradigm).

- Question 1 (`src/q1/`): Point-to-point message chain (`1a.c`), deadlock-safe blocking ring (`1b1.c`), non-blocking ring with `MPI_Isend`/`MPI_Irecv`/`MPI_Waitall` (`1b2.c`), and deadlock-free all-to-all exchange (`1c.c`).
- Question 2 (`src/q2/`): Collective MPI operations, including parallel array sum with `MPI_Scatter` and `MPI_Reduce` (`2a.c`), distributed prime counter with `MPI_Bcast` and `MPI_Gather` (`2b.c`), and matrix-vector multiplication with `MPI_Bcast`, `MPI_Scatter`, and `MPI_Gather` (`2c.c`).
- Question 3 (`src/q3/`): Parallel Performance Analyzer for Option 1 (Sum of $n$ numbers) using Python's standard library (`sum(range(...))` and `multiprocessing`) across $p \in \{1, 2, 4, 8\}$ and $n \in \{10^6, 10^7, 10^8\}$ (median of 5 runs).

## Machine Specifications
| Component | Specification |
| :--- | :--- |
| CPU Model | Intel(R) Core(TM) i7-8650U CPU @ 1.90GHz |
| Cores / Threads | 4 physical cores / 8 logical threads |
| Memory (RAM) | 15 GiB |
| Operating System | Linux 7.2.15-4-omarchy (x86_64) |

## Installation and Running

### Question 3 (Python Performance Analyzer)
Install `matplotlib` and run the full pipeline in one command:
```bash
pip install -r requirements.txt && python3 src/q3/main.py
```

### Questions 1 and 2 (MPI C Programs)
Compile and run any MPI program using `mpicc` and `mpirun`:
```bash
mpicc -O2 src/q1/1a.c -o src/q1/1a && mpirun -np 4 ./src/q1/1a
mpicc -O2 src/q1/1b1.c -o src/q1/1b1 && mpirun -np 4 ./src/q1/1b1
mpicc -O2 src/q1/1b2.c -o src/q1/1b2 && mpirun -np 6 ./src/q1/1b2
mpicc -O2 src/q1/1c.c -o src/q1/1c && mpirun -np 3 ./src/q1/1c

mpicc -O2 src/q2/2a.c -o src/q2/2a && mpirun -np 4 ./src/q2/2a
mpicc -O2 src/q2/2b.c -o src/q2/2b -lm && mpirun -np 4 ./src/q2/2b 2 100000
mpicc -O2 src/q2/2c.c -o src/q2/2c && mpirun -np 4 ./src/q2/2c
```

## Results Table

```text
Results (median of 5 runs)
---------------------------------------------------------------------------------------------------
          n |  p |   T_S (s) |   T_P (s) |  Speedup |  Eff (E) |  Cost (C) |   T_o (s) | f (Amdahl)
---------------------------------------------------------------------------------------------------
  1,000,000 |  1 |   0.02634 |   0.03029 |    0.870 |    0.870 |   0.03029 |   0.00395 |     0.0000
  1,000,000 |  2 |   0.02634 |   0.02015 |    1.307 |    0.654 |   0.04030 |   0.01396 |     0.5299
  1,000,000 |  4 |   0.02634 |   0.02114 |    1.246 |    0.311 |   0.08456 |   0.05822 |     0.7368
  1,000,000 |  8 |   0.02634 |   0.03143 |    0.838 |    0.105 |   0.25140 |   0.22506 |     1.2206
 10,000,000 |  1 |   0.25672 |   0.26966 |    0.952 |    0.952 |   0.26966 |   0.01294 |     0.0000
 10,000,000 |  2 |   0.25672 |   0.14542 |    1.765 |    0.883 |   0.29084 |   0.03412 |     0.1329
 10,000,000 |  4 |   0.25672 |   0.13693 |    1.875 |    0.469 |   0.54771 |   0.29099 |     0.3778
 10,000,000 |  8 |   0.25672 |   0.14298 |    1.796 |    0.224 |   1.14382 |   0.88710 |     0.4936
100,000,000 |  1 |   2.60440 |   2.61126 |    0.997 |    0.997 |   2.61126 |   0.00686 |     0.0000
100,000,000 |  2 |   2.60440 |   1.36092 |    1.914 |    0.957 |   2.72183 |   0.11743 |     0.0451
100,000,000 |  4 |   2.60440 |   0.83379 |    3.124 |    0.781 |   3.33515 |   0.73075 |     0.0935
100,000,000 |  8 |   2.60440 |   0.94581 |    2.754 |    0.344 |   7.56649 |   4.96209 |     0.2722
---------------------------------------------------------------------------------------------------

Problem size needed to keep E >= 0.6:
Serial rate at n=100,000,000: 38,396,604 items/s
p=1: E=0.997 (ok), T_o=0.0069s, need n ~ 395,216
p=2: E=0.957 (ok), T_o=0.1174s, need n ~ 6,763,657
p=4: E=0.781 (ok), T_o=0.7308s, need n ~ 42,087,535
p=8: E=0.344 (too small), T_o=4.9621s, need n ~ 285,791,163
```

## Performance Visualizations

### Execution Time vs. Processes
![Execution Time vs p](figures/execution_time_vs_p.png)

### Speedup vs. Processes
![Speedup vs p](figures/speedup_vs_p.png)

### Parallel Efficiency vs. Processes
![Efficiency vs p](figures/efficiency_vs_p.png)

### Total Overhead vs. Processes
![Total Overhead vs p](figures/overhead_vs_p.png)

### Combined Dashboard
![Performance Dashboard](figures/dashboard.png)

## Analysis

Summing $n$ integers with `sum(range(1, n + 1))` is a parallel reduction where each worker adds up its own slice of numbers and sends back one integer to the parent process. Because each worker only returns a single sum, communication between processes is tiny, and most of the slowdown comes from process creation and hardware limits.

At $n = 10^6$, the serial run finishes in $T_S = 0.02634\text{ s}$. Forking worker processes with `multiprocessing`, pickling the range tuples, and waiting for workers to join takes almost as long as the addition itself. Total overhead $T_o$ rises from $0.00395\text{ s}$ at $p = 1$ to $0.22506\text{ s}$ at $p = 8$. Efficiency falls from $0.870$ down to $0.105$, and at $p = 8$ the parallel run ($0.03143\text{ s}$) is actually slower than serial ($S = 0.838$).

When the problem size grows to $n = 10^7$ and $n = 10^8$, the math takes long enough to hide that fixed startup cost. At $n = 10^8$ ($T_S = 2.60440\text{ s}$), running with $p = 2$ reaches $S = 1.914$ and $E = 0.957$, with an Amdahl serial fraction of $f = 0.0451$. At $p = 4$, execution time drops to $0.83379\text{ s}$ for a peak speedup of $S = 3.124$ ($E = 0.781$, $f = 0.0935$), which means roughly $90\%$ of the program's runtime scales across the four cores.

Moving from $p = 4$ to $p = 8$ makes the program slower again ($S = 2.754$, $E = 0.344$, $T_o = 4.96209\text{ s}$). The Intel Core i7-8650U only has 4 physical cores, and the 8 logical threads come from Hyper-Threading. Putting two heavy Python workers on the same physical core makes them share the same execution pipelines, so each worker runs slower while process management overhead doubles. Based on the serial rate of $38,396,604$ items per second, keeping efficiency at $E \ge 0.60$ with $p = 8$ would require raising $n$ to about $2.86 \times 10^8$.
