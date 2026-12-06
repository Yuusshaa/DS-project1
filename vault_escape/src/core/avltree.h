#pragma once

#include <vector>

enum class AvlRotation {
    None,
    LL,
    RR,
    LR,
    RL
};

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
    AvlRotation rotationFor(int pivot, int insertedValue) const;
    bool rotateLeft(int pivot);
    bool rotateRight(int pivot);
    bool isBalanced() const;

private:
    std::vector<AvlNode> nodes_;
    int root_;

    int findParent(int child) const;
    int subtreeHeight(int node);
    void updateHeights();
    bool checkBalanced(int node) const;
};
