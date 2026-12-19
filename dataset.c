#include "dataset.h"
#include <stdlib.h>
#include <math.h>
static uint64_t xorshift64(uint64_t* state) {
    uint64_t x = *state;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    *state = x;
    return x;
}
static double rand_uniform(uint64_t* state) {
    return (xorshift64(state) >> 11) * (1.0 / 9007199254740992.0);
}
static double rand_normal(uint64_t* state) {
    double u1 = rand_uniform(state);
    double u2 = rand_uniform(state);
    if (u1 < 1e-12) u1 = 1e-12;
    return sqrt(-2.0 * log(u1)) * cos(2.0 * 3.14159265358979323846 * u2);
}
static int cmp_u64(const void* a, const void* b) {
    uint64_t va = *(const uint64_t*)a;
    uint64_t vb = *(const uint64_t*)b;
    return (va > vb) - (va < vb);
}
uint64_t* generate_dataset(size_t n, DistType dist, uint64_t seed) {
    uint64_t* arr = (uint64_t*)malloc(n * sizeof(uint64_t));
    if (!arr) return NULL;
    uint64_t rng = seed ? seed : 0x9E3779B97F4A7C15ULL;
    if (dist == DIST_LINEAR_NOISY) {
        for (size_t i = 0; i < n; i++) {
            uint64_t base = (uint64_t)(i + 1) * 100ULL;
            uint64_t jitter = xorshift64(&rng) % 85ULL;
            arr[i] = base + jitter;
        }
    } else if (dist == DIST_LOGNORMAL) {
        for (size_t i = 0; i < n; i++) {
            double z = rand_normal(&rng);
            double val = exp(12.0 + 1.45 * z) * 1000.0;
            if (val < 1.0) val = 1.0;
            if (val > 1.8e18) val = 1.8e18;
            arr[i] = (uint64_t)val;
        }
    } else {
        size_t num_clusters = 32;
        uint64_t* centers = (uint64_t*)malloc(num_clusters * sizeof(uint64_t));
        for (size_t c = 0; c < num_clusters; c++) {
            centers[c] = (uint64_t)(c + 1) * 500000000ULL + (xorshift64(&rng) % 100000000ULL);
        }
        for (size_t i = 0; i < n; i++) {
            size_t c = xorshift64(&rng) % num_clusters;
            double offset = rand_normal(&rng) * 2500000.0;
            int64_t v = (int64_t)centers[c] + (int64_t)offset;
            if (v < 1) v = 1;
            arr[i] = (uint64_t)v;
        }
        free(centers);
    }
    qsort(arr, n, sizeof(uint64_t), cmp_u64);
    for (size_t i = 1; i < n; i++) {
        if (arr[i] <= arr[i - 1]) {
            arr[i] = arr[i - 1] + 1ULL;
        }
    }
    return arr;
}
uint64_t* generate_queries(const uint64_t* keys, size_t n, size_t num_queries, int zipfian, uint64_t seed) {
    uint64_t* q = (uint64_t*)malloc(num_queries * sizeof(uint64_t));
    if (!q) return NULL;
    uint64_t rng = seed ? seed : 0xBF58476D1CE4E5B9ULL;
    for (size_t i = 0; i < num_queries; i++) {
        size_t idx;
        if (zipfian) {
            double u = rand_uniform(&rng);
            idx = (size_t)(pow(u, 2.5) * (double)(n - 1));
        } else {
            idx = (size_t)(xorshift64(&rng) % n);
        }
        q[i] = keys[idx];
    }
    return q;
}
const char* dist_name(DistType dist) {
    switch (dist) {
        case DIST_LINEAR_NOISY: return "Linear + Uniform Noise (IDs)";
        case DIST_LOGNORMAL:    return "Log-Normal Skewed (Web/Finance)";
        case DIST_CLUSTERED:    return "Multi-Modal Clustered (Sensors)";
        default:                return "Unknown";
    }
}