#ifndef DATASET_H
#define DATASET_H
#include <stdint.h>
#include <stddef.h>
typedef enum {
    DIST_LINEAR_NOISY = 1,
    DIST_LOGNORMAL = 2,
    DIST_CLUSTERED = 3
} DistType;
uint64_t* generate_dataset(size_t n, DistType dist, uint64_t seed);
uint64_t* generate_queries(const uint64_t* keys, size_t n, size_t num_queries, int zipfian, uint64_t seed);
const char* dist_name(DistType dist);
#endif