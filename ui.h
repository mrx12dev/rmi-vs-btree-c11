#ifndef UI_H
#define UI_H
#include <stddef.h>
#include <stdint.h>
#include "dataset.h"
#include "btree.h"
#include "rmi.h"
void ui_clear_screen(void);
void ui_print_banner(void);
void ui_print_architecture_diagram(void);
void ui_print_main_menu(size_t current_n, DistType current_dist, size_t current_experts, int zipfian);
void ui_print_progress(int epoch, int total_epochs, double loss);
void ui_print_benchmark_report(
    size_t n, DistType dist, size_t num_queries, int zipfian,
    const BPlusTree* btree, double btree_build_ms, double btree_ns_per_op, size_t btree_verified,
    const LearnedRMI* rmi, double rmi_build_ms, double rmi_ns_per_op, size_t rmi_verified
);
void ui_print_lookup_trace(const LearnedRMI* rmi, const BPlusTree* btree, const uint64_t* keys, size_t n, size_t sample_idx);
void ui_wait_enter(void);
#endif