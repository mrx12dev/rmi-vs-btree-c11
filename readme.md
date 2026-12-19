# Replacing Database B-trees Using Recursive Model Indexes (RMI)

**Course:** Data Structures — Group Project (Solo)  
**Author:** Kammou Mohamed  
**Student ID:** 259J52  
**Deliverable:** 1.3.4 (b) — Source Code, Build Configuration & Documentation

---

## 1. Overview

This project is a standalone, zero-dependency **C11** benchmarking engine (`rmi_bench.exe`) that compares a classical, cache-aligned **B+ Tree (Fanout 32)** against a **2-Stage Recursive Model Index (RMI)** on sorted 64-bit integer datasets.

- **Stage 1 (Router):** 16-unit ReLU Multi-Layer Perceptron (MLP) trained via SGD to approximate the key Cumulative Distribution Function (CDF).
- **Stage 2 (Experts):** Configurable closed-form Ordinary Least Squares (OLS) linear regression experts (`256`, `1,024`, or `4,096`).
- **Exactness Guarantee:** Every lookup searches within recorded worst-case error bounds `[err_left, err_right]` and automatically delegates irregular partitions (error > 256 keys) to a local **Hybrid B+ Tree Fallback**, guaranteeing **100% deterministic accuracy**.

---

## 2. Project Structure

```text
.
├── main.c         # Entry point, interactive menu, timing loop & 500K-query verification
├── dataset.h/.c   # Deterministic 64-bit dataset & query workload generator
├── btree.h/.c     # Cache-aligned B+ Tree baseline (Fanout 32, bulk loading)
├── rmi.h/.c       # 2-Stage RMI (MLP router, OLS experts, error bounds, fallback)
├── ui.h/.c        # Windows UTF-8 / ANSI terminal UI, charts & architecture diagram
├── Makefile       # Automated GCC build, run & clean configuration
├── rmi_bench.exe  # Pre-compiled standalone Windows executable (if included)
└── README.md      # Build, run & usage instructions
```

---

## 3. Prerequisites

- **OS:** Windows (uses Win32 `QueryPerformanceCounter` for nanosecond timing and Console APIs for UTF-8/ANSI rendering)
- **Compiler:** MinGW-w64 GCC supporting **ISO C11**
- **Optional:** `make` (for using the included `Makefile`)

---

## 4. Build & Run Instructions

### Option A: Using `Makefile`
```bash
make
make run
```
To remove compiled artifacts:
```bash
make clean
```

### Option B: Direct GCC Compilation
```bash
gcc -std=c11 -O3 -Wall -march=native main.c dataset.c btree.c rmi.c ui.c -o rmi_bench.exe -lm
./rmi_bench.exe
```

*(On Windows, you can also run `rmi_bench.exe` directly from PowerShell or by double-clicking it.)*

---

## 5. Sample Data & Reproducibility

No external CSV or binary data files are required. All datasets and query workloads are generated **deterministically at runtime** inside `dataset.c` using a fixed `xorshift64` PRNG seed (and Box-Muller transform for noise), ensuring strict monotonicity (`arr[i] > arr[i-1]`) and reproducible experiments.

Supported dataset configurations:
- **Dataset Sizes (`N`):** `100,000` / `1,000,000` / `5,000,000` sorted `uint64_t` keys
- **Key Distributions:** Linear + Uniform Noise, Log-Normal (Skewed), Clustered
- **Query Workloads (`500,000` queries):** Uniform Random, Zipfian Hotspot

---

## 6. Interactive Menu Options

| Option | Action | Description |
| :--- | :--- | :--- |
| `[1]` | Run Full Head-to-Head Benchmark | Builds both indexes, executes 500,000 lookups, verifies 100% accuracy, and prints scorecard + ASCII charts. |
| `[2]` | Change Dataset Size | Cycles `N` among `100K`, `1M`, and `5M` keys. |
| `[3]` | Change Key Distribution | Switches between `Linear + Noise`, `Log-Normal`, and `Clustered`. |
| `[4]` | Change RMI Expert Count | Cycles Stage-2 OLS expert count `M` among `256`, `1,024`, and `4,096`. |
| `[5]` | Toggle Query Workload | Toggles between `Uniform Random` and `Zipfian` hotspot queries. |
| `[6]` | Inspect Single-Key Lookup Trace | Compares B+ Tree pointer hops vs. RMI routing, OLS formula / Hybrid Fallback, and error window zoom. |
| `[7]` | View Architecture Diagram | Displays a side-by-side diagram of B+ Tree vs. 2-Stage Learned RMI. |
| `[0]` | Exit | Frees all allocated memory and terminates cleanly. |

---

## 7. Verified Benchmark Snapshot (Default Settings)

- **Configuration:** `N = 1,000,000` keys (`Linear + Uniform Noise`), `M = 1,024` experts, `500,000` Uniform queries
- **Memory Footprint:** `16,868.85 KB` (B+ Tree) vs. **`32.45 KB` (RMI)** — **`-99.8%` reduction**
- **Average Lookup Latency:** `260.29 ns/op` (B+ Tree) vs. **`73.31 ns/op` (RMI)** — **`3.55x` speedup**
- **Throughput:** `3.84 Mops/s` (B+ Tree) vs. **`13.64 Mops/s` (RMI)**
- **Exact Match Verification:** **`500,000 / 500,000` (`100%`)**