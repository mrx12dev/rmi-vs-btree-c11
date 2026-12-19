#include "rmi.h"
#include <stdlib.h>
#include <math.h>
#include <string.h>
static inline double norm_key(const LearnedRMI* rmi, uint64_t key) {
    return ((double)key - rmi->min_key) * rmi->inv_range;
}
static inline size_t stage1_predict_expert(const LearnedRMI* rmi, double x) {
    double out = rmi->b2;
    for (int h = 0; h < RMI_HIDDEN_UNITS; h++) {
        double z = rmi->w1[h] * x + rmi->b1[h];
        if (z > 0.0) {
            out += rmi->w2[h] * z;
        }
    }
    if (out <= 0.0) return 0;
    size_t idx = (size_t)(out * (double)rmi->num_experts);
    if (idx >= rmi->num_experts) idx = rmi->num_experts - 1;
    return idx;
}
LearnedRMI* rmi_build(const uint64_t* sorted_keys, size_t n, size_t num_experts, int epochs, TrainProgressCb cb) {
    if (!sorted_keys || n == 0 || num_experts == 0) return NULL;
    LearnedRMI* rmi = (LearnedRMI*)calloc(1, sizeof(LearnedRMI));
    if (!rmi) return NULL;
    rmi->n = n;
    rmi->num_experts = num_experts;
    rmi->min_key = (double)sorted_keys[0];
    double span = (double)(sorted_keys[n - 1] - sorted_keys[0]);
    rmi->inv_range = (span > 0.0) ? (1.0 / span) : 1.0;
    for (int h = 0; h < RMI_HIDDEN_UNITS; h++) {
        double frac = (double)(h + 1) / (double)(RMI_HIDDEN_UNITS + 1);
        rmi->w1[h] = 1.0;
        rmi->b1[h] = -frac * 0.85;
        rmi->w2[h] = 1.0 / (double)RMI_HIDDEN_UNITS;
    }
    rmi->b2 = 0.0;
    size_t sample_step = (n > 8192) ? (n / 8192) : 1;
    double lr = 0.035;
    for (int ep = 1; ep <= epochs; ep++) {
        double total_loss = 0.0;
        size_t samples = 0;
        for (size_t i = 0; i < n; i += sample_step) {
            double x = norm_key(rmi, sorted_keys[i]);
            double y_true = (double)i / (double)n;
            double hid[RMI_HIDDEN_UNITS];
            double y_pred = rmi->b2;
            for (int h = 0; h < RMI_HIDDEN_UNITS; h++) {
                double z = rmi->w1[h] * x + rmi->b1[h];
                hid[h] = (z > 0.0) ? z : 0.0;
                y_pred += rmi->w2[h] * hid[h];
            }
            double diff = y_pred - y_true;
            total_loss += diff * diff;
            samples++;
            double grad_out = 2.0 * diff;
            rmi->b2 -= lr * grad_out;
            for (int h = 0; h < RMI_HIDDEN_UNITS; h++) {
                double w2_old = rmi->w2[h];
                rmi->w2[h] -= lr * grad_out * hid[h];
                if (hid[h] > 0.0) {
                    double grad_z = grad_out * w2_old;
                    rmi->w1[h] -= lr * grad_z * x;
                    rmi->b1[h] -= lr * grad_z;
                }
            }
        }
        lr *= 0.985;
        if (cb && (ep % 5 == 0 || ep == epochs || ep == 1)) {
            cb(ep, epochs, total_loss / (double)samples);
        }
    }
    rmi->experts = (LinearExpert*)calloc(num_experts, sizeof(LinearExpert));
    size_t* counts = (size_t*)calloc(num_experts, sizeof(size_t));
    double* sum_x = (double*)calloc(num_experts, sizeof(double));
    double* sum_y = (double*)calloc(num_experts, sizeof(double));
    double* sum_xx = (double*)calloc(num_experts, sizeof(double));
    double* sum_xy = (double*)calloc(num_experts, sizeof(double));
    uint32_t* assigned = (uint32_t*)malloc(n * sizeof(uint32_t));
    for (size_t i = 0; i < n; i++) {
        double x = norm_key(rmi, sorted_keys[i]);
        size_t e = stage1_predict_expert(rmi, x);
        assigned[i] = (uint32_t)e;
        counts[e]++;
        sum_x[e] += x;
        sum_y[e] += (double)i;
        sum_xx[e] += x * x;
        sum_xy[e] += x * (double)i;
    }
    for (size_t e = 0; e < num_experts; e++) {
        if (counts[e] >= 2) {
            double c = (double)counts[e];
            double denom = c * sum_xx[e] - sum_x[e] * sum_x[e];
            if (fabs(denom) > 1e-18) {
                rmi->experts[e].slope = (c * sum_xy[e] - sum_x[e] * sum_y[e]) / denom;
                rmi->experts[e].intercept = (sum_y[e] - rmi->experts[e].slope * sum_x[e]) / c;
            } else {
                rmi->experts[e].slope = 0.0;
                rmi->experts[e].intercept = sum_y[e] / c;
            }
        } else if (counts[e] == 1) {
            rmi->experts[e].slope = 0.0;
            rmi->experts[e].intercept = sum_y[e];
        } else {
            rmi->experts[e].slope = (double)n;
            rmi->experts[e].intercept = 0.0;
        }
    }
    for (size_t i = 0; i < n; i++) {
        size_t e = assigned[i];
        double x = norm_key(rmi, sorted_keys[i]);
        double pred_f = rmi->experts[e].slope * x + rmi->experts[e].intercept;
        if (pred_f < 0.0) pred_f = 0.0;
        if (pred_f >= (double)n) pred_f = (double)(n - 1);
        size_t pred = (size_t)pred_f;
        if (pred > i) {
            uint32_t diff = (uint32_t)(pred - i);
            if (diff > rmi->experts[e].err_left) rmi->experts[e].err_left = diff;
        } else if (i > pred) {
            uint32_t diff = (uint32_t)(i - pred);
            if (diff > rmi->experts[e].err_right) rmi->experts[e].err_right = diff;
        }
    }
    rmi->memory_bytes = sizeof(LearnedRMI) + num_experts * sizeof(LinearExpert);
    rmi->fallback_count = 0;
    uint64_t total_win = 0;
    uint32_t max_win = 0;
    for (size_t e = 0; e < num_experts; e++) {
        uint32_t win = rmi->experts[e].err_left + rmi->experts[e].err_right + 1;
        total_win += win;
        if (win > max_win) max_win = win;
        if (win > RMI_ERROR_THRESHOLD && counts[e] > 0) {
            uint64_t* sub_keys = (uint64_t*)malloc(counts[e] * sizeof(uint64_t));
            size_t* sub_pos = (size_t*)malloc(counts[e] * sizeof(size_t));
            size_t k = 0;
            for (size_t i = 0; i < n; i++) {
                if (assigned[i] == e) {
                    sub_keys[k] = sorted_keys[i];
                    sub_pos[k] = i;
                    k++;
                }
            }
            BPlusTree* fb = btree_bulk_load(sub_keys, counts[e]);
            BTreeNode* leaf = fb->root;
            while (!leaf->is_leaf) leaf = leaf->ptr.children[0];
            size_t p_idx = 0;
            while (leaf) {
                for (int j = 0; j < leaf->num_keys; j++) {
                    leaf->ptr.positions[j] = sub_pos[p_idx++];
                }
                leaf = leaf->next_leaf;
            }
            rmi->experts[e].fallback_tree = fb;
            rmi->memory_bytes += fb->memory_bytes;
            rmi->fallback_count++;
            free(sub_keys);
            free(sub_pos);
        }
    }
    rmi->avg_error_window = (double)total_win / (double)num_experts;
    rmi->max_error_window = max_win;
    free(counts);
    free(sum_x);
    free(sum_y);
    free(sum_xx);
    free(sum_xy);
    free(assigned);
    return rmi;
}
size_t rmi_search(const LearnedRMI* rmi, const uint64_t* sorted_keys, uint64_t key) {
    double x = norm_key(rmi, key);
    size_t e = stage1_predict_expert(rmi, x);
    const LinearExpert* exp = &rmi->experts[e];
    if (exp->fallback_tree) {
        return btree_search(exp->fallback_tree, key);
    }
    double pred_f = exp->slope * x + exp->intercept;
    if (pred_f < 0.0) pred_f = 0.0;
    if (pred_f >= (double)rmi->n) pred_f = (double)(rmi->n - 1);
    size_t pred = (size_t)pred_f;
    size_t lo = (pred > exp->err_left) ? (pred - exp->err_left) : 0;
    size_t hi = pred + exp->err_right;
    if (hi >= rmi->n) hi = rmi->n - 1;
    while (lo <= hi) {
        size_t mid = lo + ((hi - lo) >> 1);
        uint64_t v = sorted_keys[mid];
        if (v == key) return mid;
        if (v < key) {
            lo = mid + 1;
        } else {
            if (mid == 0) break;
            hi = mid - 1;
        }
    }
    return (size_t)-1;
}
size_t rmi_predict_debug(const LearnedRMI* rmi, uint64_t key, size_t* out_expert, size_t* out_lo, size_t* out_hi) {
    double x = norm_key(rmi, key);
    size_t e = stage1_predict_expert(rmi, x);
    const LinearExpert* exp = &rmi->experts[e];
    double pred_f = exp->slope * x + exp->intercept;
    if (pred_f < 0.0) pred_f = 0.0;
    if (pred_f >= (double)rmi->n) pred_f = (double)(rmi->n - 1);
    size_t pred = (size_t)pred_f;
    *out_expert = e;
    *out_lo = (pred > exp->err_left) ? (pred - exp->err_left) : 0;
    *out_hi = (pred + exp->err_right < rmi->n) ? (pred + exp->err_right) : (rmi->n - 1);
    return pred;
}
void rmi_free(LearnedRMI* rmi) {
    if (!rmi) return;
    if (rmi->experts) {
        for (size_t e = 0; e < rmi->num_experts; e++) {
            if (rmi->experts[e].fallback_tree) {
                btree_free(rmi->experts[e].fallback_tree);
            }
        }
        free(rmi->experts);
    }
    free(rmi);
}