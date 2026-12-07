#pragma once

#include "dynarray.h"

const int AVL_ROTATION_NONE = 0;
const int AVL_ROTATION_LL = 1;
const int AVL_ROTATION_RR = 2;
const int AVL_ROTATION_LR = 3;
const int AVL_ROTATION_RL = 4;

struct AvlNode {
    int value;
    int left;
    int right;
    int height;
};

class AvlTree {
public:
    AvlTree();

    void clear();
    bool insert(int value);
    int root() const;
    int size() const;
    const AvlNode& node(int index) const;
    int balanceFactor(int index) const;
    int firstUnbalancedAncestor(int insertedValue) const;
    int rotationFor(int pivot, int insertedValue) const;
    bool rotateLeft(int pivot);
    bool rotateRight(int pivot);
    bool isBalanced() const;

private:
    Vec<AvlNode> nodes_;
    int root_;

    int findParent(int child) const;
    int subtreeHeight(int node);
    void updateHeights();
    bool checkBalanced(int node) const;
};
