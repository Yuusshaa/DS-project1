#include "avltree.h"

#include "constants.h"

#include <algorithm>
#include <cstdlib>
#include <stdexcept>

AvlTree::AvlTree() : nodes_(), root_(NONE) {}

void AvlTree::clear() {
    nodes_.clear();
    root_ = NONE;
}

bool AvlTree::insert(int value) {
    if (root_ == NONE) {
        nodes_.push_back(AvlNode{value, NONE, NONE, 1});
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
        nodes_.push_back(AvlNode{value, NONE, NONE, 1});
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
    return nodes_[static_cast<std::size_t>(index)];
}

int AvlTree::balanceFactor(int index) const {
    const AvlNode& current = node(index);
    const int leftHeight = current.left == NONE
        ? 0 : nodes_[static_cast<std::size_t>(current.left)].height;
    const int rightHeight = current.right == NONE
        ? 0 : nodes_[static_cast<std::size_t>(current.right)].height;
    return leftHeight - rightHeight;
}

int AvlTree::firstUnbalancedAncestor(int insertedValue) const {
    std::vector<int> path;
    int current = root_;
    while (current != NONE) {
        path.push_back(current);
        if (nodes_[static_cast<std::size_t>(current)].value == insertedValue) {
            break;
        }
        current = insertedValue <
            nodes_[static_cast<std::size_t>(current)].value
                ? nodes_[static_cast<std::size_t>(current)].left
                : nodes_[static_cast<std::size_t>(current)].right;
    }
    if (current == NONE) {
        return NONE;
    }
    for (std::vector<int>::reverse_iterator it = path.rbegin();
         it != path.rend(); ++it) {
        if (std::abs(balanceFactor(*it)) > 1) {
            return *it;
        }
    }
    return NONE;
}

AvlRotation AvlTree::rotationFor(int pivot, int insertedValue) const {
    const AvlNode& current = node(pivot);
    if (insertedValue < current.value) {
        if (current.left == NONE) {
            return AvlRotation::None;
        }
        return insertedValue < node(current.left).value
            ? AvlRotation::LL : AvlRotation::LR;
    }
    if (current.right == NONE) {
        return AvlRotation::None;
    }
    return insertedValue > node(current.right).value
        ? AvlRotation::RR : AvlRotation::RL;
}

bool AvlTree::rotateLeft(int pivot) {
    if (pivot < 0 || pivot >= static_cast<int>(nodes_.size())) {
        return false;
    }
    const int promoted = nodes_[static_cast<std::size_t>(pivot)].right;
    if (promoted == NONE) {
        return false;
    }
    const int parent = findParent(pivot);
    const int transfer = nodes_[static_cast<std::size_t>(promoted)].left;
    nodes_[static_cast<std::size_t>(promoted)].left = pivot;
    nodes_[static_cast<std::size_t>(pivot)].right = transfer;
    if (parent == NONE) {
        root_ = promoted;
    } else if (nodes_[static_cast<std::size_t>(parent)].left == pivot) {
        nodes_[static_cast<std::size_t>(parent)].left = promoted;
    } else {
        nodes_[static_cast<std::size_t>(parent)].right = promoted;
    }
    updateHeights();
    return true;
}

bool AvlTree::rotateRight(int pivot) {
    if (pivot < 0 || pivot >= static_cast<int>(nodes_.size())) {
        return false;
    }
    const int promoted = nodes_[static_cast<std::size_t>(pivot)].left;
    if (promoted == NONE) {
        return false;
    }
    const int parent = findParent(pivot);
    const int transfer = nodes_[static_cast<std::size_t>(promoted)].right;
    nodes_[static_cast<std::size_t>(promoted)].right = pivot;
    nodes_[static_cast<std::size_t>(pivot)].left = transfer;
    if (parent == NONE) {
        root_ = promoted;
    } else if (nodes_[static_cast<std::size_t>(parent)].left == pivot) {
        nodes_[static_cast<std::size_t>(parent)].left = promoted;
    } else {
        nodes_[static_cast<std::size_t>(parent)].right = promoted;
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
    std::vector<int> pending(1, root_);
    while (!pending.empty()) {
        const int current = pending.back();
        pending.pop_back();
        const AvlNode& currentNode =
            nodes_[static_cast<std::size_t>(current)];
        if (currentNode.left == child || currentNode.right == child) {
            return current;
        }
        if (currentNode.left != NONE) {
            pending.push_back(currentNode.left);
        }
        if (currentNode.right != NONE) {
            pending.push_back(currentNode.right);
        }
    }
    return NONE;
}

int AvlTree::subtreeHeight(int index) {
    if (index == NONE) {
        return 0;
    }
    AvlNode& current = nodes_[static_cast<std::size_t>(index)];
    current.height = 1 + std::max(subtreeHeight(current.left),
                                  subtreeHeight(current.right));
    return current.height;
}

void AvlTree::updateHeights() {
    subtreeHeight(root_);
}

bool AvlTree::checkBalanced(int index) const {
    if (index == NONE) {
        return true;
    }
    const AvlNode& current = nodes_[static_cast<std::size_t>(index)];
    return std::abs(balanceFactor(index)) <= 1 &&
        checkBalanced(current.left) && checkBalanced(current.right);
}
