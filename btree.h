#ifndef BTREE_H
#define BTREE_H
#include <stdint.h>
#include <stddef.h>
#define BTREE_FANOUT 32
typedef struct BTreeNode {
    int is_leaf;
    int num_keys;
    uint64_t keys[BTREE_FANOUT];
    union {
        struct BTreeNode* children[BTREE_FANOUT + 1];
        size_t positions[BTREE_FANOUT];
    } ptr;
    struct BTreeNode* next_leaf;
} BTreeNode;
typedef struct {
    BTreeNode* root;
    size_t node_count;
    size_t memory_bytes;
    int height;
} BPlusTree;
BPlusTree* btree_bulk_load(const uint64_t* sorted_keys, size_t n);
size_t btree_search(const BPlusTree* tree, uint64_t key);
void btree_free(BPlusTree* tree);
#endif