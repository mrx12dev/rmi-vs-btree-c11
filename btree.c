#include "btree.h"
#include <stdlib.h>
#include <string.h>
static BTreeNode* alloc_node(BPlusTree* tree, int is_leaf) {
    BTreeNode* node = (BTreeNode*)calloc(1, sizeof(BTreeNode));
    if (!node) return NULL;
    node->is_leaf = is_leaf;
    tree->node_count++;
    tree->memory_bytes += sizeof(BTreeNode);
    return node;
}
BPlusTree* btree_bulk_load(const uint64_t* sorted_keys, size_t n) {
    if (!sorted_keys || n == 0) return NULL;
    BPlusTree* tree = (BPlusTree*)calloc(1, sizeof(BPlusTree));
    if (!tree) return NULL;
    tree->memory_bytes = sizeof(BPlusTree);
    size_t leaf_cap = BTREE_FANOUT;
    size_t num_leaves = (n + leaf_cap - 1) / leaf_cap;
    BTreeNode** level = (BTreeNode**)malloc(num_leaves * sizeof(BTreeNode*));
    size_t idx = 0;
    for (size_t i = 0; i < num_leaves; i++) {
        BTreeNode* leaf = alloc_node(tree, 1);
        size_t count = (n - idx < leaf_cap) ? (n - idx) : leaf_cap;
        leaf->num_keys = (int)count;
        for (size_t j = 0; j < count; j++) {
            leaf->keys[j] = sorted_keys[idx];
            leaf->ptr.positions[j] = idx;
            idx++;
        }
        if (i > 0) level[i - 1]->next_leaf = leaf;
        level[i] = leaf;
    }
    int height = 1;
    size_t curr_count = num_leaves;
    while (curr_count > 1) {
        size_t max_children = BTREE_FANOUT + 1;
        size_t next_count = (curr_count + max_children - 1) / max_children;
        BTreeNode** next_level = (BTreeNode**)malloc(next_count * sizeof(BTreeNode*));
        size_t c_idx = 0;
        for (size_t p = 0; p < next_count; p++) {
            BTreeNode* internal = alloc_node(tree, 0);
            size_t rem = curr_count - c_idx;
            size_t take = (rem < max_children) ? rem : max_children;
            internal->ptr.children[0] = level[c_idx];
            for (size_t k = 1; k < take; k++) {
                BTreeNode* child = level[c_idx + k];
                BTreeNode* leftmost = child;
                while (!leftmost->is_leaf) {
                    leftmost = leftmost->ptr.children[0];
                }
                internal->keys[k - 1] = leftmost->keys[0];
                internal->ptr.children[k] = child;
            }
            internal->num_keys = (int)(take - 1);
            c_idx += take;
            next_level[p] = internal;
        }
        free(level);
        level = next_level;
        curr_count = next_count;
        height++;
    }
    tree->root = level[0];
    tree->height = height;
    free(level);
    return tree;
}
size_t btree_search(const BPlusTree* tree, uint64_t key) {
    const BTreeNode* curr = tree->root;
    while (!curr->is_leaf) {
        int lo = 0, hi = curr->num_keys - 1;
        int child_idx = curr->num_keys;
        while (lo <= hi) {
            int mid = lo + ((hi - lo) >> 1);
            if (key < curr->keys[mid]) {
                child_idx = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        curr = curr->ptr.children[child_idx];
    }
    int lo = 0, hi = curr->num_keys - 1;
    while (lo <= hi) {
        int mid = lo + ((hi - lo) >> 1);
        if (curr->keys[mid] == key) {
            return curr->ptr.positions[mid];
        } else if (curr->keys[mid] < key) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return (size_t)-1;
}
static void free_node_rec(BTreeNode* node) {
    if (!node) return;
    if (!node->is_leaf) {
        for (int i = 0; i <= node->num_keys; i++) {
            free_node_rec(node->ptr.children[i]);
        }
    }
    free(node);
}
void btree_free(BPlusTree* tree) {
    if (!tree) return;
    free_node_rec(tree->root);
    free(tree);
}