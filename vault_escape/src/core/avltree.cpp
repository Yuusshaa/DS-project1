#include "avltree.h"

#include "constants.h"

#include <cstdlib>
#include <stdexcept>

AvlTree::AvlTree() : nodes_(), root_(NONE) {}

void AvlTree::clear() {
    nodes_.clear();
    root_ = NONE;
}

bool AvlTree::insert(int value) {
    if (root_ == NONE) {
        nodes_.push(AvlNode{value, NONE, NONE, 1});
        root_ = 0;
        return true;
    }

    int current = root_;
    while (true) {
        if (value == nodes_[current].value) {
            return false;
        }
        const bool left = value < nodes_[current].value;
        const int child = left ? nodes_[current].left : nodes_[current].right;
        if (child != NONE) {
            current = child;
            continue;
        }
        const int inserted = static_cast<int>(nodes_.size());
        nodes_.push(AvlNode{value, NONE, NONE, 1});
        if (left) {
            nodes_[current].left = inserted;
        } else {
            nodes_[current].right = inserted;
        }
        updateHeights();
        return true;
    }
}

int AvlTree::root() const {
    return root_;
}

int AvlTree::size() const {
    return static_cast<int>(nodes_.size());
}

const AvlNode& AvlTree::node(int index) const {
    if (index < 0 || index >= static_cast<int>(nodes_.size())) {
        throw std::out_of_range("AVL node index out of range");
    }
    return nodes_[index];
}

int AvlTree::balanceFactor(int index) const {
    const AvlNode& current = node(index);
    const int leftHeight = current.left == NONE
        ? 0 : nodes_[current.left].height;
    const int rightHeight = current.right == NONE
        ? 0 : nodes_[current.right].height;
    return leftHeight - rightHeight;
}

int AvlTree::firstUnbalancedAncestor(int insertedValue) const {
    Vec<int> path;
    int current = root_;
    while (current != NONE) {
        path.push(current);
        if (nodes_[current].value == insertedValue) {
            break;
        }
        current = insertedValue <
            nodes_[current].value
                ? nodes_[current].left
                : nodes_[current].right;
    }
    if (current == NONE) {
        return NONE;
    }
    for (int i = path.size() - 1; i >= 0; --i) {
        if (std::abs(balanceFactor(path[i])) > 1) {
            return path[i];
        }
    }
    return NONE;
}

int AvlTree::rotationFor(int pivot, int insertedValue) const {
    const AvlNode& current = node(pivot);
    if (insertedValue < current.value) {
        if (current.left == NONE) {
            return AVL_ROTATION_NONE;
        }
        return insertedValue < node(current.left).value
            ? AVL_ROTATION_LL : AVL_ROTATION_LR;
    }
    if (current.right == NONE) {
        return AVL_ROTATION_NONE;
    }
    return insertedValue > node(current.right).value
        ? AVL_ROTATION_RR : AVL_ROTATION_RL;
}

bool AvlTree::rotateLeft(int pivot) {
    if (pivot < 0 || pivot >= static_cast<int>(nodes_.size())) {
        return false;
    }
    const int promoted = nodes_[pivot].right;
    if (promoted == NONE) {
        return false;
    }
    const int parent = findParent(pivot);
    const int transfer = nodes_[promoted].left;
    nodes_[promoted].left = pivot;
    nodes_[pivot].right = transfer;
    if (parent == NONE) {
        root_ = promoted;
    } else if (nodes_[parent].left == pivot) {
        nodes_[parent].left = promoted;
    } else {
        nodes_[parent].right = promoted;
    }
    updateHeights();
    return true;
}

bool AvlTree::rotateRight(int pivot) {
    if (pivot < 0 || pivot >= static_cast<int>(nodes_.size())) {
        return false;
    }
    const int promoted = nodes_[pivot].left;
    if (promoted == NONE) {
        return false;
    }
    const int parent = findParent(pivot);
    const int transfer = nodes_[promoted].right;
    nodes_[promoted].right = pivot;
    nodes_[pivot].left = transfer;
    if (parent == NONE) {
        root_ = promoted;
    } else if (nodes_[parent].left == pivot) {
        nodes_[parent].left = promoted;
    } else {
        nodes_[parent].right = promoted;
    }
    updateHeights();
    return true;
}

bool AvlTree::isBalanced() const {
    return checkBalanced(root_);
}

int AvlTree::findParent(int child) const {
    if (child == root_ || root_ == NONE) {
        return NONE;
    }
    Vec<int> pending;
    pending.push(root_);
    while (!pending.empty()) {
        const int current = pending.pop();
        const AvlNode& currentNode = nodes_[current];
        if (currentNode.left == child || currentNode.right == child) {
            return current;
        }
        if (currentNode.left != NONE) {
            pending.push(currentNode.left);
        }
        if (currentNode.right != NONE) {
            pending.push(currentNode.right);
        }
    }
    return NONE;
}

int AvlTree::subtreeHeight(int index) {
    if (index == NONE) {
        return 0;
    }
    AvlNode& current = nodes_[index];
    const int leftHeight = subtreeHeight(current.left);
    const int rightHeight = subtreeHeight(current.right);
    current.height = 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
    return current.height;
}

void AvlTree::updateHeights() {
    subtreeHeight(root_);
}

bool AvlTree::checkBalanced(int index) const {
    if (index == NONE) {
        return true;
    }
    const AvlNode& current = nodes_[index];
    return std::abs(balanceFactor(index)) <= 1 &&
        checkBalanced(current.left) && checkBalanced(current.right);
}
