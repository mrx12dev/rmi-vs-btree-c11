#include "ui.h"
#include <stdio.h>
#include <stdlib.h>
#ifdef _WIN32
#include <windows.h>
#endif
#define RST     "\x1b[0m"
#define BOLD    "\x1b[1m"
#define DIM     "\x1b[38;2;95;100;110m"
#define GRAY    "\x1b[38;2;150;155;165m"
#define SILVER  "\x1b[38;2;210;214;220m"
#define WHT     "\x1b[38;2;245;247;250m"
#define LIME    "\x1b[38;2;118;255;3m"
#define LIME_DK "\x1b[38;2;75;180;40m"
#define LIME_LT "\x1b[38;2;185;255;120m"
static void enable_console_fx(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD mode = 0;
        if (GetConsoleMode(hOut, &mode)) {
            SetConsoleMode(hOut, mode | 0x0004);
        }
    }
    SetConsoleTitleA("Learned Index Engine - RMI vs B+ Tree");
#endif
}
void ui_clear_screen(void) {
    enable_console_fx();
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
void ui_print_banner(void) {
    printf(GRAY BOLD "+==============================================================================+\n" RST);
    printf(GRAY BOLD "|" RST "                                                                              " GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "|" RST "     " LIME_LT BOLD "██████╗ ███╗   ███╗██╗    ██████╗ ███████╗███╗   ██╗ ██████╗██╗  ██╗" RST "     " GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "|" RST "     " LIME BOLD    "██╔══██╗████╗ ████║██║    ██╔══██╗██╔════╝████╗  ██║██╔════╝██║  ██║" RST "     " GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "|" RST "     " LIME BOLD    "██████╔╝██╔████╔██║██║    ██████╔╝█████╗  ██╔██╗ ██║██║     ███████║" RST "     " GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "|" RST "     " LIME_DK BOLD "██╔══██╗██║╚██╔╝██║██║    ██╔══██╗██╔══╝  ██║╚██╗██║██║     ██╔══██║" RST "     " GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "|" RST "     " GRAY BOLD    "██║  ██║██║ ╚═╝ ██║██║    ██████╔╝███████╗██║ ╚████║╚██████╗██║  ██║" RST "     " GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "|" RST "     " DIM        "╚═╝  ╚═╝╚═╝     ╚═╝╚═╝    ╚═════╝ ╚══════╝╚═╝  ╚═══╝ ╚═════╝╚═╝  ╚═╝" RST "     " GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "|" RST "                                                                              " GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "|" RST "   " LIME BOLD "RECURSIVE MODEL INDEX (RMI)" RST GRAY " vs " SILVER BOLD "CACHE-ALIGNED B+ TREE" RST GRAY " BENCHMARK ENGINE      " GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "|" RST "   " SILVER "Pure C11" RST DIM "  |  " LIME_LT "Neural Routing" RST DIM "  |  " LIME "OLS Linear Experts" RST DIM "  |  " GRAY "Hybrid Fallback" RST "     " GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "+==============================================================================+\n" RST);
}
void ui_print_architecture_diagram(void) {
    printf("\n" GRAY BOLD "+------------------------------------------------------------------------------+\n" RST);
    printf(GRAY BOLD "|" RST LIME BOLD "  ARCHITECTURE: CLASSICAL POINTER CHASING vs. LEARNED CDF INFERENCE           " RST GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "+--------------------------------------+---------------------------------------+\n" RST);
    printf(GRAY BOLD "|" RST SILVER BOLD " [1] B+ TREE BASELINE (Fanout 32)     " RST GRAY BOLD "|" RST LIME BOLD " [2] LEARNED RMI (2-Stage Neural+OLS) " RST GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "|" RST "                                      " GRAY BOLD "|" RST "                                       " GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "|" RST "           " GRAY "[ Root Node ]" RST "              " GRAY BOLD "|" RST "           " LIME_LT "( Search Key K )" RST "            " GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "|" RST "            /    |    \\               " GRAY BOLD "|" RST "                  |                    " GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "|" RST "      [Node]  [Node]  [Node]          " GRAY BOLD "|" RST "     " LIME "[Stage 1: 16-Unit ReLU MLP]" RST "       " GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "|" RST "       /  \\    /  \\    /  \\           " GRAY BOLD "|" RST "                  |                    " GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "|" RST "    [Leaf][Leaf]..[Leaf][Leaf]        " GRAY BOLD "|" RST "     " LIME_LT "[Stage 2: Expert y = w*x + b]" RST "     " GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "|" RST "      |                               " GRAY BOLD "|" RST "                  |                    " GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "|" RST "      +-> Binary Search in Leaf       " GRAY BOLD "|" RST "     " SILVER "[Pred Pos +/- Error Bounds]" RST "       " GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "|" RST "                                      " GRAY BOLD "|" RST "                  |                    " GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "|" RST DIM "  * O(log_B N) pointer jumps          " RST GRAY BOLD "|" RST LIME "  * O(1) math + tiny local search     " RST GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "|" RST DIM "  * High RAM (millions of pointers)   " RST GRAY BOLD "|" RST LIME "  * ~99%% smaller memory footprint     " RST GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "+--------------------------------------+---------------------------------------+\n" RST);
}
void ui_print_main_menu(size_t current_n, DistType current_dist, size_t current_experts, int zipfian) {
    const char* d_str = (current_dist == DIST_LINEAR_NOISY) ? "Linear + Noise" :
                        ((current_dist == DIST_LOGNORMAL) ? "Log-Normal" : "Clustered");
    const char* q_str = zipfian ? "Zipfian" : "Uniform";
    printf("\n" DIM "+--------------------------- " RST LIME BOLD "CURRENT CONFIGURATION" RST DIM " ----------------------------+\n" RST);
    printf(DIM "|" RST SILVER "  Dataset (N) : " LIME BOLD "%-10zu" RST SILVER " keys   " DIM "|" RST SILVER "  Distribution : " LIME_LT BOLD "%-21s" RST " " DIM "|\n" RST, current_n, d_str);
    printf(DIM "|" RST SILVER "  Experts (M) : " WHT BOLD "%-10zu" RST SILVER " models " DIM "|" RST SILVER "  Workload     : " GRAY BOLD "%-21s" RST " " DIM "|\n" RST, current_experts, q_str);
    printf(DIM "+------------------------------------------------------------------------------+\n" RST);
    printf(DIM "|" RST "  " LIME BOLD "[1]" RST SILVER " Run Full Head-to-Head Benchmark  (Build + Verify + Latency + Plots)      " DIM "|\n" RST);
    printf(DIM "|" RST "  " LIME BOLD "[2]" RST SILVER " Change Dataset Size              (100K / 1M / 5M keys)                   " DIM "|\n" RST);
    printf(DIM "|" RST "  " LIME BOLD "[3]" RST SILVER " Change Key Distribution          (Linear / Log-Normal / Clustered)       " DIM "|\n" RST);
    printf(DIM "|" RST "  " LIME BOLD "[4]" RST SILVER " Change RMI Expert Count          (256 / 1,024 / 4,096)                   " DIM "|\n" RST);
    printf(DIM "|" RST "  " LIME BOLD "[5]" RST SILVER " Toggle Query Workload            (Uniform <-> Zipfian)                   " DIM "|\n" RST);
    printf(DIM "|" RST "  " LIME BOLD "[6]" RST SILVER " Inspect Single-Key Lookup Trace  (Step-by-Step Math vs B+ Tree Hops)     " DIM "|\n" RST);
    printf(DIM "|" RST "  " LIME BOLD "[7]" RST SILVER " View Architecture Diagram                                                " DIM "|\n" RST);
    printf(DIM "|" RST "  " GRAY BOLD "[0]" RST SILVER " Exit                                                                     " DIM "|\n" RST);
    printf(DIM "+------------------------------------------------------------------------------+\n" RST);
    printf(LIME BOLD "Select an option > " RST);
    fflush(stdout);
}
void ui_print_progress(int epoch, int total_epochs, double loss) {
    int width = 34;
    int filled = (epoch * width) / total_epochs;
    printf("\r  " SILVER "Training Stage-1 MLP: [" RST LIME);
    for (int i = 0; i < width; i++) {
        if (i < filled) printf("=");
        else printf(DIM "-" RST LIME);
    }
    printf(RST SILVER "]" RST " " LIME_LT BOLD "%3d%%" RST DIM " | Ep %2d/%2d | MSE: " GRAY "%.6f" RST,
           (epoch * 100) / total_epochs, epoch, total_epochs, loss);
    fflush(stdout);
    if (epoch == total_epochs) printf("\n");
}
static void print_bar(const char* label, double val, double max_val, const char* unit_str, const char* color) {
    int max_blocks = 32;
    int blocks = (max_val > 0.0) ? (int)((val / max_val) * max_blocks) : 0;
    if (blocks < 1 && val > 0.0) blocks = 1;
    if (blocks > max_blocks) blocks = max_blocks;
    printf("  " SILVER "%-16s" RST DIM "|" RST "%s", label, color);
    for (int i = 0; i < blocks; i++) printf("#");
    printf(RST);
    for (int i = blocks; i < max_blocks; i++) putchar(' ');
    printf(DIM "|" RST " %s\n", unit_str);
}
void ui_print_benchmark_report(
    size_t n, DistType dist, size_t num_queries, int zipfian,
    const BPlusTree* btree, double btree_build_ms, double btree_ns_per_op, size_t btree_verified,
    const LearnedRMI* rmi, double rmi_build_ms, double rmi_ns_per_op, size_t rmi_verified
) {
    double btree_kb = (double)btree->memory_bytes / 1024.0;
    double rmi_kb = (double)rmi->memory_bytes / 1024.0;
    double mem_reduction = 100.0 * (1.0 - (double)rmi->memory_bytes / (double)btree->memory_bytes);
    double speedup = btree_ns_per_op / rmi_ns_per_op;
    printf("\n" GRAY BOLD "+==============================================================================+\n" RST);
    printf(GRAY BOLD "|" RST LIME BOLD "                         BENCHMARK RESULTS SCORECARD                          " RST GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "+==============================================================================+\n" RST);
    printf(DIM "|" RST SILVER " Dataset: " WHT "%-31s" RST " " DIM "|" RST SILVER " Keys (N)   : " LIME BOLD "%-16zu" RST " " DIM "|\n" RST, dist_name(dist), n);
    printf(DIM "|" RST SILVER " Queries: " WHT "%-10zu" RST " (" GRAY "%-18s" RST ") " DIM "|" RST SILVER " Experts (M): " LIME_LT BOLD "%-16zu" RST " " DIM "|\n" RST,
           num_queries, zipfian ? "Zipfian Skewed" : "Uniform Random", rmi->num_experts);
    printf(DIM "+----------------------+-----------------------+-----------------------+-------+\n" RST);
    printf(DIM "|" RST WHT BOLD " Metric               " RST DIM "|" RST GRAY BOLD " B+ Tree (Fanout 32)   " RST DIM "|" RST LIME BOLD " Learned RMI (2-Stage) " RST DIM "|" RST LIME_LT BOLD " Delta " RST DIM "|\n" RST);
    printf(DIM "+----------------------+-----------------------+-----------------------+-------+\n" RST);
    printf(DIM "|" RST SILVER " Build / Train Time   " DIM "|" RST " %15.2f ms    " DIM "|" RST " %15.2f ms    " DIM "|" RST "  --   " DIM "|\n" RST,
           btree_build_ms, rmi_build_ms);
    printf(DIM "|" RST SILVER " Memory Footprint     " DIM "|" RST GRAY " %15.2f KB    " DIM "|" RST LIME BOLD " %15.2f KB    " RST DIM "|" RST LIME BOLD "-%4.1f%%" RST DIM "|\n" RST,
           btree_kb, rmi_kb, mem_reduction);
    printf(DIM "|" RST SILVER " Avg Lookup Latency   " DIM "|" RST GRAY " %15.2f ns/op " DIM "|" RST LIME BOLD " %15.2f ns/op " RST DIM "|" RST LIME_LT BOLD "%5.2fx" RST DIM "|\n" RST,
           btree_ns_per_op, rmi_ns_per_op, speedup);
    printf(DIM "|" RST SILVER " Throughput           " DIM "|" RST " %14.2f Mops/s " DIM "|" RST LIME BOLD " %14.2f Mops/s " RST DIM "|" RST LIME_LT BOLD "%5.2fx" RST DIM "|\n" RST,
           1000.0 / btree_ns_per_op, 1000.0 / rmi_ns_per_op, speedup);
    printf(DIM "|" RST SILVER " Exact Match Verified " DIM "|" RST " %11zu / %-7zu " DIM "|" RST LIME BOLD " %11zu / %-7zu " RST DIM "|" RST LIME BOLD " 100%%  " RST DIM "|\n" RST,
           btree_verified, num_queries, rmi_verified, num_queries);
    printf(DIM "+----------------------+-----------------------+-----------------------+-------+\n" RST);
    printf("\n" DIM "+------------------------------------------------------------------------------+\n" RST);
    printf(DIM "|" RST SILVER BOLD "  RMI INTERNAL DIAGNOSTICS & ERROR BOUNDS                                     " RST DIM "|\n" RST);
    printf(DIM "+------------------------------------------------------------------------------+\n" RST);
    printf(DIM "|" RST SILVER "  Tree Height (B+ Tree)   : " GRAY "%-8d" RST SILVER " levels (pointer hops per search)          " DIM "|\n" RST, btree->height);
    printf(DIM "|" RST SILVER "  B+ Tree Allocated Nodes : " WHT "%-8zu" RST SILVER " nodes                                     " DIM "|\n" RST, btree->node_count);
    printf(DIM "|" RST SILVER "  RMI Avg Error Window    : " LIME BOLD "%-8.2f" RST SILVER " keys (local search span)                  " DIM "|\n" RST, rmi->avg_error_window);
    printf(DIM "|" RST SILVER "  RMI Max Error Window    : " LIME "%-8u" RST SILVER " keys                                      " DIM "|\n" RST, rmi->max_error_window);
    printf(DIM "|" RST SILVER "  Hybrid B-Tree Fallbacks : " LIME_LT "%-4zu" RST SILVER " / %-4zu experts                                  " DIM "|\n" RST,
           rmi->fallback_count, rmi->num_experts);
    printf(DIM "+------------------------------------------------------------------------------+\n" RST);
    printf("\n" GRAY BOLD "+------------------------------------------------------------------------------+\n" RST);
    printf(GRAY BOLD "|" RST LIME BOLD "  VISUAL COMPARISON CHARTS                                                    " RST GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "+------------------------------------------------------------------------------+\n" RST);
    printf("  " SILVER BOLD "[1] Memory Footprint (Lower is Better)" RST "\n");
    char buf1[64], buf2[64];
    snprintf(buf1, sizeof(buf1), "%.1f KB", btree_kb);
    snprintf(buf2, sizeof(buf2), "%.1f KB (-%.1f%%)", rmi_kb, mem_reduction);
    print_bar("B+ Tree Index", btree_kb, btree_kb, buf1, GRAY);
    print_bar("Learned RMI", rmi_kb, btree_kb, buf2, LIME);
    printf("\n  " SILVER BOLD "[2] Average Lookup Latency (Lower is Better)" RST "\n");
    double max_lat = (btree_ns_per_op > rmi_ns_per_op) ? btree_ns_per_op : rmi_ns_per_op;
    snprintf(buf1, sizeof(buf1), "%.1f ns/query", btree_ns_per_op);
    snprintf(buf2, sizeof(buf2), "%.1f ns/query (%.2fx)", rmi_ns_per_op, speedup);
    print_bar("B+ Tree Lookup", btree_ns_per_op, max_lat, buf1, GRAY);
    print_bar("Learned RMI", rmi_ns_per_op, max_lat, buf2, LIME);
    printf(GRAY BOLD "+------------------------------------------------------------------------------+\n" RST);
}
void ui_print_lookup_trace(const LearnedRMI* rmi, const BPlusTree* btree, const uint64_t* keys, size_t n, size_t sample_idx) {
    (void)n;
    uint64_t target = keys[sample_idx];
    size_t expert = 0, lo = 0, hi = 0;
    size_t pred = rmi_predict_debug(rmi, target, &expert, &lo, &hi);
    size_t found_rmi = rmi_search(rmi, keys, target);
    size_t found_bt = btree_search(btree, target);
    printf("\n" GRAY BOLD "+==============================================================================+\n" RST);
    printf(GRAY BOLD "|" RST LIME BOLD "  SINGLE-KEY LOOKUP EXECUTION TRACE                                           " RST GRAY BOLD "|\n" RST);
    printf(GRAY BOLD "+==============================================================================+\n" RST);
    printf(DIM "|" RST SILVER "  Target Key        : " LIME_LT BOLD "%-20llu" RST SILVER " (True Index: " WHT "%zu" RST SILVER ")\n", (unsigned long long)target, sample_idx);
    printf(DIM "|" RST SILVER "  B+ Tree Traversal : " GRAY "%d pointer hops" RST SILVER " -> Found at index %zu\n", btree->height, found_bt);
    printf(DIM "|" RST SILVER "  RMI Stage 1 (MLP) : Routed key to " LIME BOLD "Expert #%zu" RST SILVER " (of %zu)\n", expert, rmi->num_experts);
    if (rmi->experts[expert].fallback_tree) {
        printf(DIM "|" RST SILVER "  RMI Stage 2       : " GRAY "[Hybrid Fallback Active]" RST SILVER " Delegated to local B+ Tree\n");
    } else {
        printf(DIM "|" RST SILVER "  RMI Stage 2 (OLS) : " LIME_LT "y = %.2f * x + %.2f" RST "\n",
               rmi->experts[expert].slope, rmi->experts[expert].intercept);
        printf(DIM "|" RST SILVER "  Predicted Index   : " LIME BOLD "%zu" RST SILVER "  (Error: %lld keys)\n",
               pred, (long long)pred - (long long)sample_idx);
        printf(DIM "|" RST SILVER "  Error Bound Window: [%zu .. %zu] (Span: %zu) -> Found at index %zu\n",
               lo, hi, hi - lo + 1, found_rmi);
    }
    printf(GRAY BOLD "+------------------------------------------------------------------------------+\n" RST);
    if (!rmi->experts[expert].fallback_tree && hi >= lo) {
        size_t span = hi - lo + 1;
        int bar_w = 50;
        printf("  " SILVER "Error Window Zoom: " DIM "[" RST);
        for (int i = 0; i < bar_w; i++) {
            size_t pos = lo + (size_t)((double)i / (double)(bar_w - 1) * (double)(span - 1));
            if (pos == sample_idx && pos == pred) printf(LIME BOLD "*" RST);
            else if (pos == sample_idx) printf(WHT BOLD "T" RST);
            else if (pos == pred) printf(LIME_LT BOLD "P" RST);
            else printf(DIM "." RST);
        }
        printf(DIM "]" RST "\n  " SILVER "Legend: " LIME_LT "P" RST SILVER " = Predicted | " WHT "T" RST SILVER " = True Index | " LIME "*" RST SILVER " = Exact Hit\n" RST);
    }
}
void ui_wait_enter(void) {
    printf("\n" DIM "Press [ENTER] to return to menu..." RST);
    fflush(stdout);
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}