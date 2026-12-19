# Replacing Database B-trees Using Recursive Model Indexes (RMI)

![C11](https://img.shields.io/badge/Language-C11-blue.svg)
![Zero Dependencies](https://img.shields.io/badge/Dependencies-None%20(Stdlib%20%2B%20Win32)-success.svg)
![Platform](https://img.shields.io/badge/Platform-Windows%20(MinGW%20GCC)-lightgrey.svg)

A standalone, zero-dependency **C11** benchmarking engine (`rmi_bench.exe`) that implements and compares a two-stage **Recursive Model Index (RMI)** directly against a cache-aligned **B+ Tree** baseline (fanout `32`).

Inspired by Kraska et al. (*SIGMOD '18*), this project demonstrates how learned index structures replace pointer-chasing across tree levels with lightweight arithmetic inference—reducing memory footprint by **99.8%** and accelerating point lookups by **3.55x** while preserving **100% exact retrieval accuracy**.

---

## 📊 Key Benchmark Results

Measured on **1,000,000 sorted 64-bit keys** (`Linear + Uniform Noise`), **1,024 Stage-2 OLS experts**, and **500,000 uniform point queries**:

| Metric | B+ Tree (Fanout 32) | Learned RMI (2-Stage) | Comparison |
| :--- | :---: | :---: | :--- |
| **Build / Train Time** | `12.16 ms` | `68.81 ms` | B+ Tree builds `5.66x` faster |
| **Index Memory Footprint** | `16,868.85 KB` (`16.47 MB`) | `32.45 KB` | **`-99.8%` (`519.8x` smaller)** |
| **Average Lookup Latency** | `260.29 ns/op` | `73.31 ns/op` | **`3.55x` faster** |
| **Lookup Throughput** | `3.84 Mops/s` | `13.64 Mops/s` | **`3.55x` higher throughput** |
| **Exact Match Verified** | `500,000 / 500,000` | `500,000 / 500,000` | **`100%` exact accuracy** |

* **Cache Residency:** The `32.45 KB` RMI fits completely inside a single CPU core's L1/L2 cache, avoiding DRAM stalls caused by pointer-chasing through `32,227` B+ Tree nodes (`4` levels).
* **Amortization Break-Even:** At `186.98 ns` saved per lookup, the one-time training overhead (`56.65 ms`) is recouped after **~302,974 queries**.

---

## ✨ Features

* **Pure C11 Implementation:** Built from scratch with zero external machine learning libraries.
* **2-Stage Hybrid RMI Architecture:**
  * **Stage 1:** 16-unit ReLU Multi-Layer Perceptron (MLP) trained via SGD.
  * **Stage 2:** Closed-form Ordinary Least Squares (OLS) linear experts (`256`, `1,024`, or `4,096`).
  * **Exactness Guarantee:** Worst-case `[err_left, err_right]` error bounds per expert with error-bounded binary search.
  * **Hybrid Fallback:** Automatically delegates partitions exceeding `256` keys of error to a local B+ Tree (e.g., on irregular `Clustered` datasets).
* **Deterministic Dataset Generator:** Built-in `xorshift64` PRNG supporting `Linear + Noise`, `Log-Normal`, and `Clustered` distributions (`100K`, `1M`, or `5M` keys) with `Uniform` and `Zipfian` query workloads.
* **Interactive Console UI:** UTF-8/ANSI Windows terminal interface with live training progress bars, ASCII comparison charts, side-by-side architecture diagram, and single-key lookup tracing.

---

## 🗂️ Project Structure

```text
rmi-vs-btree-c11/
├── main.c          # Menu loop, high-resolution QueryPerformanceCounter timer & verification
├── dataset.c / .h  # Deterministic 64-bit sorted datasets & query workload generator
├── btree.c / .h    # Bulk-loaded B+ Tree baseline (Fanout 32)
├── rmi.c / .h      # 2-Stage RMI (16-unit ReLU MLP, OLS experts, error bounds, fallback)
├── ui.c / .h       # Windows UTF-8/ANSI terminal UI, charts, architecture diagram & trace
├── Makefile        # One-command compilation, execution & cleanup
└── README.md       # Project documentation
