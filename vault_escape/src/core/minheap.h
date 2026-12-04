#pragma once

#include "dynarray.h"

struct HeapItem {
    int key;
    int a;
    int b;
};

class MinHeap {
public:
    void push(int key, int a, int b = 0);
    HeapItem top() const;
    HeapItem pop();
    bool empty() const;
    int size() const;
    HeapItem at(int i) const;
    void clear();

private:
    Vec<HeapItem> items_;

    static bool less(const HeapItem& left, const HeapItem& right);
    void siftUp(int i);
    void siftDown(int i);
};
