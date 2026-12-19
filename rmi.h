#ifndef RMI_H
#define RMI_H
#include <stdint.h>
#include <stddef.h>
#include "btree.h"
#define RMI_HIDDEN_UNITS 16
#define RMI_ERROR_THRESHOLD 256
typedef struct {
    double slope;
    double intercept;
    uint32_t err_left;
    uint32_t err_right;
    BPlusTree* fallback_tree;
} LinearExpert;
typedef struct {
    double w1[RMI_HIDDEN_UNITS];
    double b1[RMI_HIDDEN_UNITS];
    double w2[RMI_HIDDEN_UNITS];
    double b2;
    double min_key;
    double inv_range;
    size_t num_experts;
    size_t n;
    LinearExpert* experts;
    size_t memory_bytes;
    size_t fallback_count;
    double avg_error_window;
    uint32_t max_error_window;
} LearnedRMI;
typedef void (*TrainProgressCb)(int epoch, int total_epochs, double loss);
LearnedRMI* rmi_build(const uint64_t* sorted_keys, size_t n, size_t num_experts, int epochs, TrainProgressCb cb);
size_t rmi_search(const LearnedRMI* rmi, const uint64_t* sorted_keys, uint64_t key);
size_t rmi_predict_debug(const LearnedRMI* rmi, uint64_t key, size_t* out_expert, size_t* out_lo, size_t* out_hi);
void rmi_free(LearnedRMI* rmi);
#endif