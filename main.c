#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "dataset.h"
#include "btree.h"
#include "rmi.h"
#include "ui.h"
#ifdef _WIN32
#include <windows.h>
static double now_ns(void) {
    static LARGE_INTEGER freq = {0};
    if (freq.QuadPart == 0) QueryPerformanceFrequency(&freq);
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart * 1e9 / (double)freq.QuadPart;
}
#else
#include <time.h>
static double now_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec * 1e9 + (double)ts.tv_nsec;
}
#endif
static void run_full_benchmark(size_t n, DistType dist, size_t num_experts, int zipfian) {
    size_t num_queries = 500000;
    printf("\n[1/4] Generating %zu sorted 64-bit keys (%s)...\n", n, dist_name(dist));
    uint64_t* keys = generate_dataset(n, dist, 20261216ULL);
    if (!keys) {
        printf("Error: Memory allocation failed.\n");
        return;
    }
    uint64_t* queries = generate_queries(keys, n, num_queries, zipfian, 987654321ULL);
    printf("[2/4] Bulk-loading Cache-Aligned B+ Tree (Fanout %d)...\n", BTREE_FANOUT);
    double t0 = now_ns();
    BPlusTree* btree = btree_bulk_load(keys, n);
    double t1 = now_ns();
    double btree_build_ms = (t1 - t0) / 1e6;
    printf("[3/4] Training 2-Stage Recursive Model Index (%zu experts)...\n", num_experts);
    double t2 = now_ns();
    LearnedRMI* rmi = rmi_build(keys, n, num_experts, 60, ui_print_progress);
    double t3 = now_ns();
    double rmi_build_ms = (t3 - t2) / 1e6;
    printf("[4/4] Executing %zu benchmark lookups & verifying 100%% accuracy...\n", num_queries);
    volatile size_t sink = 0;
    size_t btree_verified = 0;
    double tb0 = now_ns();
    for (size_t i = 0; i < num_queries; i++) {
        size_t pos = btree_search(btree, queries[i]);
        if (pos < n && keys[pos] == queries[i]) btree_verified++;
        sink ^= pos;
    }
    double tb1 = now_ns();
    double btree_ns_per_op = (tb1 - tb0) / (double)num_queries;
    size_t rmi_verified = 0;
    double tr0 = now_ns();
    for (size_t i = 0; i < num_queries; i++) {
        size_t pos = rmi_search(rmi, keys, queries[i]);
        if (pos < n && keys[pos] == queries[i]) rmi_verified++;
        sink ^= pos;
    }
    double tr1 = now_ns();
    double rmi_ns_per_op = (tr1 - tr0) / (double)num_queries;
    (void)sink;
    ui_print_benchmark_report(
        n, dist, num_queries, zipfian,
        btree, btree_build_ms, btree_ns_per_op, btree_verified,
        rmi, rmi_build_ms, rmi_ns_per_op, rmi_verified
    );
    btree_free(btree);
    rmi_free(rmi);
    free(queries);
    free(keys);
}
static void run_single_trace(size_t n, DistType dist, size_t num_experts) {
    printf("\nPreparing dataset (%zu keys) and training RMI for live trace...\n", n);
    uint64_t* keys = generate_dataset(n, dist, 20261216ULL);
    BPlusTree* btree = btree_bulk_load(keys, n);
    LearnedRMI* rmi = rmi_build(keys, n, num_experts, 50, ui_print_progress);
    size_t sample_idx = (n * 63) / 100;
    ui_print_lookup_trace(rmi, btree, keys, n, sample_idx);
    btree_free(btree);
    rmi_free(rmi);
    free(keys);
}
int main(void) {
    size_t n = 1000000;
    DistType dist = DIST_LINEAR_NOISY;
    size_t num_experts = 1024;
    int zipfian = 0;
    while (1) {
        ui_clear_screen();
        ui_print_banner();
        ui_print_main_menu(n, dist, num_experts, zipfian);
        int choice = -1;
        if (scanf("%d", &choice) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            continue;
        }
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
        if (choice == 0) {
            printf("\nExiting Learned Index Benchmark Engine. Goodbye!\n");
            break;
        } else if (choice == 1) {
            run_full_benchmark(n, dist, num_experts, zipfian);
            ui_wait_enter();
        } else if (choice == 2) {
            if (n == 100000) n = 1000000;
            else if (n == 1000000) n = 5000000;
            else n = 100000;
        } else if (choice == 3) {
            if (dist == DIST_LINEAR_NOISY) dist = DIST_LOGNORMAL;
            else if (dist == DIST_LOGNORMAL) dist = DIST_CLUSTERED;
            else dist = DIST_LINEAR_NOISY;
        } else if (choice == 4) {
            if (num_experts == 256) num_experts = 1024;
            else if (num_experts == 1024) num_experts = 4096;
            else num_experts = 256;
        } else if (choice == 5) {
            zipfian = !zipfian;
        } else if (choice == 6) {
            run_single_trace(n, dist, num_experts);
            ui_wait_enter();
        } else if (choice == 7) {
            ui_print_architecture_diagram();
            ui_wait_enter();
        }
    }
    return 0;
}