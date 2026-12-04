#include "minheap.h"

#include <stdexcept>

void MinHeap::push(int key, int a, int b) {
    HeapItem item = {key, a, b};
    items_.push(item);
    siftUp(items_.size() - 1);
}

HeapItem MinHeap::top() const {
    if (empty()) {
        throw std::out_of_range("MinHeap::top on empty heap");
    }
    return items_[0];
}

HeapItem MinHeap::pop() {
    if (empty()) {
        HeapItem emptyItem = {0, 0, 0};
        return emptyItem;
    }
    HeapItem result = items_[0];
    HeapItem last = items_.pop();
    if (!items_.empty()) {
        items_[0] = last;
        siftDown(0);
    }
    return result;
}

bool MinHeap::empty() const {
    return items_.empty();
}

int MinHeap::size() const {
    return items_.size();
}

HeapItem MinHeap::at(int i) const {
    if (i < 0 || i >= items_.size()) {
        throw std::out_of_range("MinHeap::at index out of range");
    }
    return items_[i];
}

void MinHeap::clear() {
    items_.clear();
}

bool MinHeap::less(const HeapItem& left, const HeapItem& right) {
    if (left.key != right.key) {
        return left.key < right.key;
    }
    if (left.a != right.a) {
        return left.a < right.a;
    }
    return left.b < right.b;
}

void MinHeap::siftUp(int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (!less(items_[i], items_[parent])) {
            break;
        }
        HeapItem temp = items_[i];
        items_[i] = items_[parent];
        items_[parent] = temp;
        i = parent;
    }
}

void MinHeap::siftDown(int i) {
    while (true) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;
        if (left < items_.size() && less(items_[left], items_[smallest])) {
            smallest = left;
        }
        if (right < items_.size() && less(items_[right], items_[smallest])) {
            smallest = right;
        }
        if (smallest == i) {
            return;
        }
        HeapItem temp = items_[i];
        items_[i] = items_[smallest];
        items_[smallest] = temp;
        i = smallest;
    }
}
